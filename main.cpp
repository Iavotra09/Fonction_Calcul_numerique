#include <iostream>
#include <string>
#include "Resolution.h"

int main()
{
    std::string expr;
    std::cout << "Fonction: ";
    std::cin >> expr;

    double a, b;
    double solution;
    std::cout << "a: ";
    std::cin >> a;
    std::cout << "b: ";
    std::cin >> b;
    std::cout << std::endl;
    
    //Resolution exo([](double x) { return 2*x; });
    Resolution exo;
    exo.setF(expr);
    exo.setA(a);
    exo.setB(b);
    exo.continuite();
    exo.monotonie();
    solution=exo.methDichotomie();
    std::cout << "Etape 3:" << "--> Solution (Méthode de Dichotomie): " << solution << std::endl;
    solution=exo.methNewtonRaphson();
    std::cout << "        --> Solution (Méthode de Newton-Raphson): " << solution << std::endl;

    return 0;
}