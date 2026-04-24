#ifndef RESOLUTION_H
#define RESOLUTION_H

#include <functional>
#include <string>

enum TypeFonc
{
    POLYNOME,
    FRACTION,
    RACINE,
    LOGARITHME,
    EXPONENTIELLE,
    TRIGONOMETRIE,
    MIXTE
};

class Resolution
{
    private:
        std::function<double(double)> f;
        std::function<double(double)> df;
        TypeFonc type;
        double a;
        double b;

    public:
        //Resolution(std::function<double(double)> dfunc);
        Resolution();
        void setA(double borneA);
        void setB(double borneB);
        void setF(std::string& expr);
        
        TypeFonc typeFonction(std::string& expr);
        std::function<double(double)> transformeFonction(std::string& expr);
        std::function<double(double)> deriveeNumerique();
        void continuite();
        void monotonie();
        double methDichotomie();
        double methNewtonRaphson();
        ~Resolution();
};

#endif