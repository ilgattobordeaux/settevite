// Missão 4: preço de uma call por simulação, contra a fórmula exata de Black-Scholes.
//
// Uso: mission04 [pasta_dos_resultados]
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <random>

#include "mc/option.hpp"

namespace {
constexpr std::uint64_t kSeed = 42;
constexpr std::uint64_t kPaths = 1000000;
constexpr int kRepetitions = 2000;
constexpr std::uint64_t kPathsPerRepetition = 10000;
}  // namespace

int main(int argc, char** argv) {
    const std::filesystem::path out_dir = argc > 1 ? argv[1] : "missions/04_call/results";
    std::filesystem::create_directories(out_dir);
    std::ofstream csv(out_dir / "price.csv");
    if (!csv) {
        std::fprintf(stderr, "Não consegui escrever em %s\n", out_dir.string().c_str());
        return 2;
    }

    const mc::CallOption call{100.0, 100.0, 0.05, 0.20, 1.0};
    const double exact = mc::black_scholes_call(call);
    std::mt19937_64 rng(kSeed);
    bool ok = true;

    // 1. Uma só simulação que vai crescendo: o preço e a margem de erro à medida que entram futuros.
    std::printf("Call com strike 100. Preço exato (Black-Scholes): %.4f\n\n", exact);
    std::printf("%9s  %9s  %s\n", "futuros", "preço", "margem a 95%");
    csv << "n,price,ci_low,ci_high,exact\n";
    mc::RunningStats stats;
    double next_row = 100.0, next_print = 100.0;
    for (std::uint64_t i = 1; i <= kPaths; ++i) {
        stats.add(mc::sample_discounted_payoff(call, rng));
        if (static_cast<double>(i) >= next_row - 0.5) {   // -0.5: folga para arredondamentos
            const mc::Estimate est = stats.estimate();
            csv << i << ',' << est.mean << ',' << est.ci_low << ',' << est.ci_high << ',' << exact << '\n';
            next_row *= std::pow(10.0, 1.0 / 20.0);       // 20 pontos por cada fator de 10
            if (static_cast<double>(i) >= next_print - 0.5) {
                std::printf("%9llu  %9.4f  +/- %.4f\n", static_cast<unsigned long long>(i), est.mean,
                            est.ci_high - est.mean);
                next_print *= 10.0;
            }
        }
    }

    // 2. Verificação com vários strikes: um erro podia passar despercebido num só.
    std::printf("\n%7s  %9s  %9s  %s\n", "strike", "simulado", "exato", "distância (em erros padrão)");
    for (double strike : {80.0, 90.0, 100.0, 110.0, 120.0}) {
        mc::CallOption option = call;
        option.strike = strike;
        const mc::Estimate est = mc::price_call(option, kPaths, rng);
        const double reference = mc::black_scholes_call(option);
        const double distance = (est.mean - reference) / est.std_error;
        std::printf("%7.0f  %9.4f  %9.4f  %+.2f\n", strike, est.mean, reference, distance);
        ok = ok && std::abs(distance) < 4.0;
    }

    // 3. A margem de erro é honesta? Cerca de 95% dos intervalos têm de conter o preço exato.
    int hits = 0;
    for (int i = 0; i < kRepetitions; ++i) {
        hits += mc::price_call(call, kPathsPerRepetition, rng).contains(exact) ? 1 : 0;
    }
    const double coverage = static_cast<double>(hits) / kRepetitions;
    ok = ok && std::abs(coverage - 0.95) < 4.0 * std::sqrt(0.95 * 0.05 / kRepetitions);

    std::printf("\nIntervalos que contêm o preço exato: %.2f%% de %d (teoria: 95%%)\n", 100.0 * coverage,
                kRepetitions);
    std::printf("Dados do gráfico: %s\n", out_dir.string().c_str());
    std::printf("Verificação: %s\n", ok ? "OK" : "FALHOU");
    return ok ? 0 : 1;
}
