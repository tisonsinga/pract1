#include "Statistics.h"
#include <algorithm>
#include <cmath>
#include <numeric>

namespace Statistics {
    double media(std::vector<double> datos) {
        if (datos.empty()) return 0.0;
        double suma = std::accumulate(datos.begin(), datos.end(), 0.0);
        return suma / datos.size();
    }

    double mediana(std::vector<double> datos) {
        if (datos.empty()) return 0.0;
        std::sort(datos.begin(), datos.end());
        size_t n = datos.size();
        if (n % 2 == 0) return (datos[n / 2 - 1] + datos[n / 2]) / 2.0;
        else return datos[n / 2];
    }

    double desviacionEstandar(std::vector<double> datos) {
        if (datos.size() < 2) return 0.0;
        double m = media(datos);
        double sumaCuadrados = 0.0;
        for (double val : datos) {
            double dif = val - m;
            sumaCuadrados += dif * dif;
        }
        return std::sqrt(sumaCuadrados / (datos.size() - 1));
    }

    double percentil(std::vector<double> datos, double p) {
        if (datos.empty()) return 0.0;
        std::sort(datos.begin(), datos.end());
        double indice = (p / 100.0) * (datos.size() - 1);
        size_t inferior = static_cast<size_t>(std::floor(indice));
        size_t superior = static_cast<size_t>(std::ceil(indice));
        if (inferior == superior) return datos[inferior];
        double fraccion = indice - inferior;
        return datos[inferior] * (1.0 - fraccion) + datos[superior] * fraccion;
    }

    double maximo(const std::vector<double>& datos) {
        if (datos.empty()) return 0.0;
        return *std::max_element(datos.begin(), datos.end());
    }

    double minimo(const std::vector<double>& datos) {
        if (datos.empty()) return 0.0;
        return *std::min_element(datos.begin(), datos.end());
    }
}