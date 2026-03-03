#ifndef STATISTICS_H
#define STATISTICS_H
#include <vector>

namespace Statistics {
    double media(std::vector<double> datos);
    double mediana(std::vector<double> datos);
    double desviacionEstandar(std::vector<double> datos);
    double percentil(std::vector<double> datos, double p);
    double maximo(const std::vector<double>& datos);
    double minimo(const std::vector<double>& datos);
}
#endif