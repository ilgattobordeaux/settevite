// Missão 1: o erro de Monte Carlo cai mesmo com 1/sqrt(N)?
//
// Para cada N repetimos a estimativa de pi muitas vezes e medimos o erro verdadeiro (sabemos pi).
// Uma só repetição não chegava: podia acertar por sorte.
//
// Uso: mission01 [ficheiro.csv]
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <random>
#include <string>
#include <vector>

#include "mc/pi.hpp"

namespace {

constexpr double kPi = 3.14159265358979323846;
constexpr int kRepetitions = 400;
constexpr std::uint64_t kSeed = 42;

// Declive da reta que melhor se ajusta aos pontos (mínimos quadrados).
double fit_slope(const std::vector<double>& x, const std::vector<double>& y) {
    double mean_x = 0.0, mean_y = 0.0;
    for (std::size_t i = 0; i < x.size(); ++i) {
        mean_x += x[i] / x.size();
        mean_y += y[i] / y.size();
    }
    double num = 0.0, den = 0.0;
    for (std::size_t i = 0; i < x.size(); ++i) {
        num += (x[i] - mean_x) * (y[i] - mean_y);
        den += (x[i] - mean_x) * (x[i] - mean_x);
    }
    return num / den;
}

}  // namespace

int main(int argc, char** argv) {
    const std::filesystem::path csv_path =
        argc > 1 ? argv[1] : "missions/01_pi/results/convergence.csv";
    if (csv_path.has_parent_path()) {
        std::filesystem::create_directories(csv_path.parent_path());
    }
    std::ofstream csv(csv_path);
    if (!csv) {
        std::fprintf(stderr, "Não consegui escrever em %s\n", csv_path.string().c_str());
        return 2;
    }
    csv << "n,rmse,theory,coverage\n";

    std::mt19937_64 rng(kSeed);

    // Cada amostra vale 4 com probabilidade p = pi/4, senão 0. O desvio padrão exato é 4*sqrt(p(1-p)).
    const double p = kPi / 4.0;
    const double sigma = 4.0 * std::sqrt(p * (1.0 - p));

    std::vector<double> log_n, log_rmse;
    int total_hits = 0, total_runs = 0;

    std::printf("%9s  %12s  %12s  %s\n", "N", "erro medido", "sigma/raiz(N)", "IC 95% contém pi");
    for (std::uint64_t n : {100, 316, 1000, 3162, 10000, 31623, 100000, 316228, 1000000}) {
        double sum_sq_error = 0.0;
        int hits = 0;
        for (int rep = 0; rep < kRepetitions; ++rep) {
            const mc::Estimate est = mc::estimate_pi(n, rng);
            const double error = est.mean - kPi;
            sum_sq_error += error * error;
            hits += est.contains(kPi) ? 1 : 0;
        }
        // Erro típico (raiz do erro quadrático médio): ao quadrado, erros + e - não se cancelam.
        const double rmse = std::sqrt(sum_sq_error / kRepetitions);
        const double theory = sigma / std::sqrt(static_cast<double>(n));
        const double coverage = static_cast<double>(hits) / kRepetitions;

        std::printf("%9llu  %12.6f  %12.6f  %.1f%%\n", static_cast<unsigned long long>(n), rmse,
                    theory, 100.0 * coverage);
        csv << n << ',' << rmse << ',' << theory << ',' << coverage << '\n';

        log_n.push_back(std::log10(static_cast<double>(n)));
        log_rmse.push_back(std::log10(rmse));
        total_hits += hits;
        total_runs += kRepetitions;
    }

    // erro = sigma * N^(-1/2)  =>  log(erro) = log(sigma) - 1/2 * log(N): uma reta de declive -1/2.
    const double slope = fit_slope(log_n, log_rmse);
    const double coverage = static_cast<double>(total_hits) / total_runs;
    const bool ok = std::abs(slope + 0.5) < 0.02 && std::abs(coverage - 0.95) < 0.015;

    std::printf("\nDeclive log-log: %.4f (teoria: -0.5)\n", slope);
    std::printf("Cobertura do IC: %.2f%% (teoria: 95%%)\n", 100.0 * coverage);
    std::printf("Dados do gráfico: %s\n", csv_path.string().c_str());
    std::printf("Verificação: %s\n", ok ? "OK" : "FALHOU");
    return ok ? 0 : 1;   // 0 = sucesso; é assim que o ctest sabe se passou
}
