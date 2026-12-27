#include "mc/gbm.hpp"

#include <cmath>
#include <stdexcept>

#include "mc/random.hpp"

namespace mc {

std::vector<double> simulate_gbm_path(const GbmParams& params, double years, int steps,
                                      std::mt19937_64& rng) {
    if (params.s0 <= 0.0 || params.sigma < 0.0 || years <= 0.0 || steps < 1) {
        throw std::invalid_argument("simulate_gbm_path: parâmetros inválidos");
    }
    const double dt = years / steps;

    // Iguais em todos os dias, por isso calculam-se uma só vez, fora do ciclo.
    // O -sigma^2/2 compensa o facto de, ao multiplicar, as subidas ganharem mais do que
    // as descidas perdem. Sem ele, a média cresceria mais depressa do que mu.
    const double drift = (params.mu - 0.5 * params.sigma * params.sigma) * dt;
    const double shock_size = params.sigma * std::sqrt(dt);

    std::vector<double> path;
    path.reserve(steps + 1);
    path.push_back(params.s0);
    // Esta fórmula é exata para o GBM: usar passos maiores não cria erro.
    // As marcas [imagem] dizem a scripts/plot_mission04_image.py que linhas mostrar.
    // [imagem]
    for (int day = 0; day < steps; ++day) {
        const double shock = shock_size * standard_normal(rng);
        path.push_back(path.back() * std::exp(drift + shock));
    }
    // [/imagem]
    return path;
}

double gbm_final_price(const GbmParams& params, double years, std::mt19937_64& rng) {
    // A mesma fórmula do ciclo acima, com um passo do tamanho do prazo inteiro.
    return gbm_exact_quantile(params, years, standard_normal(rng));
}

double gbm_exact_mean(const GbmParams& params, double years) {
    return params.s0 * std::exp(params.mu * years);
}

double gbm_exact_quantile(const GbmParams& params, double years, double z) {
    return params.s0 * std::exp((params.mu - 0.5 * params.sigma * params.sigma) * years +
                                params.sigma * std::sqrt(years) * z);
}

}  // namespace mc
