// Dados para a imagem de apresentação: muitos futuros de uma ação e o preço da call que sai deles.
//
// Uso: mission04_image [pasta_dos_resultados]
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <random>
#include <vector>

#include "mc/estimator.hpp"
#include "mc/gbm.hpp"
#include "mc/option.hpp"

using mc::simulate_gbm_path;

int main(int argc, char** argv) {
    constexpr int kPathsToDraw = 3000;  // desenhar todos daria só uma mancha
    constexpr int days = 252;
    constexpr int kBinWidth = 2;        // largura de cada barra do histograma, em euros
    constexpr int kBins = 200;          // cobre preços de 0 a 400

    const std::filesystem::path out_dir = argc > 1 ? argv[1] : "missions/04_call/results";
    std::filesystem::create_directories(out_dir);
    std::ofstream paths_csv(out_dir / "image_paths.csv");
    std::ofstream histogram_csv(out_dir / "image_histogram.csv");
    std::ofstream summary_csv(out_dir / "image_summary.csv");
    if (!paths_csv || !histogram_csv || !summary_csv) {
        std::fprintf(stderr, "Não consegui escrever em %s\n", out_dir.string().c_str());
        return 2;
    }

    const mc::CallOption call{100.0, 100.0, 0.05, 0.20, 1.0};
    // Neutro ao risco: a ação cresce à taxa de juro (ver README da Missão 4).
    const mc::GbmParams stock{call.spot, call.rate, call.sigma};
    const double strike = call.strike;
    const double years = call.years;
    const double discount = std::exp(-call.rate * years);

    std::mt19937_64 rng(42);
    mc::RunningStats price;
    std::vector<int> histogram(kBins, 0);
    int above_strike = 0;

    // Guarda o que o gráfico precisa: onde acabou este futuro e, para os primeiros, o caminho todo.
    int saved = 0;
    const auto save_for_plot = [&](const std::vector<double>& path) {
        const double last = path.back();
        if (last > strike) ++above_strike;
        ++histogram[std::min(static_cast<int>(last / kBinWidth), kBins - 1)];
        if (saved++ < kPathsToDraw) {   // uma linha do ficheiro por cada futuro
            for (int day = 0; day <= days; ++day) paths_csv << (day ? "," : "") << path[day];
            paths_csv << '\n';
        }
    };

    // [imagem]
    for (int future = 0; future < 100'000; ++future) {
        const auto path = simulate_gbm_path(stock, years, days, rng);
        const double gain = std::max(path.back() - strike, 0.0);
        price.add(discount * gain);
        save_for_plot(path);
    }
    // [/imagem]

    histogram_csv << "low,high,count\n";
    for (int b = 0; b < kBins; ++b) {
        histogram_csv << b * kBinWidth << ',' << (b + 1) * kBinWidth << ',' << histogram[b] << '\n';
    }

    const mc::Estimate est = price.estimate();
    const double exact = mc::black_scholes_call(call);
    summary_csv << "futures,strike,price,margin,exact,share_above\n"
                << est.n << ',' << strike << ',' << est.mean << ',' << est.ci_high - est.mean << ','
                << exact << ',' << static_cast<double>(above_strike) / est.n << '\n';
    std::printf("Preço: %.4f +/- %.4f (exato: %.4f)\n", est.mean, est.ci_high - est.mean, exact);
    std::printf("Futuros acima do strike: %.2f%%\n", 100.0 * above_strike / est.n);
    return std::abs(est.mean - exact) < 4.0 * est.std_error ? 0 : 1;
}
