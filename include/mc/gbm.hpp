// Movimento browniano geométrico (GBM): o modelo clássico para o preço de uma ação.
#pragma once

#include <random>
#include <vector>

namespace mc {

struct GbmParams {
    double s0;      // preço de hoje
    double mu;      // crescimento médio por ano (0.05 = 5%)
    double sigma;   // volatilidade por ano (0.20 = 20%)
};

// Um futuro possível: o preço em steps+1 momentos igualmente espaçados, de hoje até `years`.
// O primeiro valor é sempre s0.
std::vector<double> simulate_gbm_path(const GbmParams& params, double years, int steps,
                                      std::mt19937_64& rng);

// Só o preço final, sem o caminho. Chega para opções que dependem apenas do último preço, e
// poupa trabalho: um único passo em vez de 252.
double gbm_final_price(const GbmParams& params, double years, std::mt19937_64& rng);

// Média exata do preço daqui a `years` anos: s0 * e^(mu * years). Serve para verificar a simulação.
double gbm_exact_mean(const GbmParams& params, double years);

// Preço exato que fica z desvios padrão acima (z > 0) ou abaixo (z < 0) do centro.
// Com z = -1.645 e z = +1.645 obtém-se a faixa que contém 90% dos futuros.
double gbm_exact_quantile(const GbmParams& params, double years, double z);

}  // namespace mc
