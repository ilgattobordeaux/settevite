// Missão 2: simular trajetórias de preço e verificar que E[S_T] = S_0 * e^(mu*T).
//
// Uso: mission02 [pasta_dos_resultados]
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <random>
#include <vector>

#include "mc/estimator.hpp"
#include "mc/gbm.hpp"

namespace {

constexpr int kPaths = 100000;
constexpr int kPathsToPlot = 300;   // só estas vão para o ficheiro do gráfico
constexpr int kSteps = 252;         // dias de bolsa num ano
constexpr double kYears = 1.0;
constexpr double kZ90 = 1.6448536269514722;   // 90% de uma normal está entre -kZ90 e +kZ90
constexpr std::uint64_t kSeed = 42;

}  // namespace

int main(int argc, char** argv) {
    const std::filesystem::path out_dir = argc > 1 ? argv[1] : "missions/02_gbm/results";
    std::filesystem::create_directories(out_dir);
    std::ofstream paths_csv(out_dir / "paths.csv");
    std::ofstream summary_csv(out_dir / "summary.csv");
    if (!paths_csv || !summary_csv) {
        std::fprintf(stderr, "Não consegui escrever em %s\n", out_dir.string().c_str());
        return 2;
    }

    const mc::GbmParams params{100.0, 0.05, 0.20};
    std::mt19937_64 rng(kSeed);

    const double band_low = mc::gbm_exact_quantile(params, kYears, -kZ90);
    const double band_high = mc::gbm_exact_quantile(params, kYears, kZ90);

    // Um estimador (o da Missão 1) por cada dia: dá a média e o erro ao longo do ano
    // sem guardar as 100 000 trajetórias em memória.
    std::vector<mc::RunningStats> stats(kSteps + 1);
    int inside_band = 0;

    paths_csv << "path,day,price\n";
    for (int p = 0; p < kPaths; ++p) {
        const std::vector<double> path = mc::simulate_gbm_path(params, kYears, kSteps, rng);
        for (int day = 0; day <= kSteps; ++day) {
            stats[day].add(path[day]);
            if (p < kPathsToPlot) paths_csv << p << ',' << day << ',' << path[day] << '\n';
        }
        if (band_low <= path.back() && path.back() <= band_high) ++inside_band;
    }

    summary_csv << "day,mean,std_error,exact_mean,low90,high90\n";
    for (int day = 0; day <= kSteps; ++day) {
        const double t = kYears * day / kSteps;
        const mc::Estimate est = stats[day].estimate();
        summary_csv << day << ',' << est.mean << ',' << est.std_error << ','
                    << mc::gbm_exact_mean(params, t) << ','
                    << mc::gbm_exact_quantile(params, t, -kZ90) << ','
                    << mc::gbm_exact_quantile(params, t, kZ90) << '\n';
    }

    // Verificação 1: a média simulada contra a fórmula exata, no fim de cada trimestre.
    // Limite de 4 erros padrão: por azar só se passa daí cerca de 1 vez em 16 000.
    bool ok = true;
    std::printf("%5s  %12s  %12s  %10s  %s\n", "dia", "média", "exato", "erro pad.",
                "distância (em erros padrão)");
    for (int day : {63, 126, 189, 252}) {
        const mc::Estimate est = stats[day].estimate();
        const double exact = mc::gbm_exact_mean(params, kYears * day / kSteps);
        const double distance = (est.mean - exact) / est.std_error;
        std::printf("%5d  %12.4f  %12.4f  %10.4f  %+.2f\n", day, est.mean, exact, est.std_error,
                    distance);
        ok = ok && std::abs(distance) < 4.0;
    }

    // Verificação 2: a largura do leque, que depende da volatilidade.
    const double fraction = static_cast<double>(inside_band) / kPaths;
    const double fraction_se = std::sqrt(0.9 * 0.1 / kPaths);
    ok = ok && std::abs(fraction - 0.9) < 4.0 * fraction_se;

    std::printf("\nPreços finais entre %.2f e %.2f: %.2f%% (teoria: 90%%)\n", band_low, band_high,
                100.0 * fraction);
    std::printf("Dados do gráfico: %s\n", out_dir.string().c_str());
    std::printf("Verificação: %s\n", ok ? "OK" : "FALHOU");
    return ok ? 0 : 1;
}
