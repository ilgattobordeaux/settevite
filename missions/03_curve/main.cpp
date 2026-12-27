// Mission 3: discount future payments with the EIOPA curve.
// Usage: mission03 [curve.csv] [output_dir]
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <exception>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "mc/yield_curve.hpp"

namespace {

struct CurveFile {
    std::vector<double> rates;
    std::vector<double> reference_discounts;
};

CurveFile read_curve(const std::filesystem::path& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("não consegui abrir " + path.string());

    CurveFile curve;
    std::string line;
    bool header_seen = false;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        if (!header_seen) {
            header_seen = true;
            continue;
        }
        std::istringstream fields(line);
        int maturity = 0;
        double rate = 0.0, reference = 0.0;
        char comma1 = 0, comma2 = 0;
        fields >> maturity >> comma1 >> rate >> comma2 >> reference;
        if (!fields || maturity != static_cast<int>(curve.rates.size()) + 1) {
            throw std::runtime_error("linha inválida na curva: " + line);
        }
        curve.rates.push_back(rate);
        curve.reference_discounts.push_back(reference);
    }
    return curve;
}

int run(const std::filesystem::path& curve_path, const std::filesystem::path& out_dir) {
    const CurveFile input = read_curve(curve_path);
    const mc::YieldCurve curve(input.rates);
    const mc::YieldCurve lower = curve.shifted(-0.01);

    std::filesystem::create_directories(out_dir);
    std::ofstream csv(out_dir / "curve.csv");
    if (!csv) throw std::runtime_error("não consegui escrever em " + out_dir.string());
    csv << "maturity,spot_rate,discount\n";
    for (int t = 1; t <= curve.max_maturity(); ++t) {
        csv << t << ',' << curve.spot_rate(t) << ',' << curve.discount(t) << '\n';
    }

    std::printf("Quanto valem hoje 100 euros recebidos no futuro\n");
    std::printf("%5s  %8s  %10s  %20s\n", "anos", "taxa", "valem hoje", "se a taxa descer 1pp");
    for (int t : {1, 5, 10, 20, 30, 60}) {
        std::printf("%5d  %7.3f%%  %10.2f  %20.2f\n", t, 100.0 * curve.spot_rate(t),
                    100.0 * curve.discount(t), 100.0 * lower.discount(t));
    }

    const std::vector<double> pension(30, 100.0);
    const double pv = curve.present_value(pension);
    const double pv_lower = lower.present_value(pension);
    std::printf("\nPagar 100 euros por ano durante 30 anos (3000 no total) custa hoje %.2f\n", pv);
    std::printf("Se as taxas descerem 1 ponto percentual: %.2f (%+.1f%%)\n", pv_lower,
                100.0 * (pv_lower / pv - 1.0));

    // Compare with discount factors rebuilt from EIOPA's Smith-Wilson coefficients.
    // The tolerance is the rounding of the published rates (5 decimals).
    bool ok = true;
    double worst = 0.0;
    for (int t = 1; t <= curve.max_maturity(); ++t) {
        const double diff = std::abs(curve.discount(t) - input.reference_discounts[t - 1]);
        const double allowed = 1.01 * 0.000005 * t * curve.discount(t) / (1.0 + curve.spot_rate(t));
        worst = std::max(worst, diff);
        ok = ok && diff <= allowed;
    }
    std::printf("\nMaior diferença para a referência da EIOPA em %d prazos: %.7f\n",
                curve.max_maturity(), worst);
    std::printf("Dados do gráfico: %s\n", out_dir.string().c_str());
    std::printf("Verificação: %s\n", ok ? "OK" : "FALHOU");
    return ok ? 0 : 1;
}

}  // namespace

int main(int argc, char** argv) {
    try {
        return run(argc > 1 ? argv[1] : "missions/03_curve/data/eiopa_eur_20261130.csv",
                   argc > 2 ? argv[2] : "missions/03_curve/results");
    } catch (const std::exception& error) {
        std::fprintf(stderr, "Erro: %s\n", error.what());
        return 2;
    }
}
