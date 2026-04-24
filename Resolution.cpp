#include <iostream>
#include <string>
#include <functional>
#include <cmath>
#include <muParser.h>
#include "Resolution.h"

//Resolution::Resolution(std::function<double(double)> dfunc): df(dfunc) {}
Resolution::Resolution() {}

void Resolution::setA(double borneA)
{
    a=borneA;
}

void Resolution::setB(double borneB)
{
    b=borneB;
}

void Resolution::setF(std::string& expr)
{
    f=transformeFonction(expr);
    type=typeFonction(expr);
    df=deriveeNumerique();
}

TypeFonc Resolution::typeFonction(std::string& expr)
{
    bool fraction = (expr.find('/') != std::string::npos);
    bool racine = (expr.find("sqrt") != std::string::npos);
    bool log = (expr.find("log") != std::string::npos);
    bool exp = (expr.find("exp") != std::string::npos);
    bool trigo = (expr.find("sin") != std::string::npos || expr.find("cos") != std::string::npos || expr.find("tan") != std::string::npos);
      
    int nbTypes = fraction + racine + log + exp + trigo;

    if(nbTypes > 1)
        return MIXTE;
    if(fraction)
        return FRACTION;
    if(racine)
        return RACINE;
    if(log)
        return LOGARITHME;
    if(exp)             
        return EXPONENTIELLE;
    if (trigo)   
        return TRIGONOMETRIE;
    
    return POLYNOME;
}

std::function<double(double)> Resolution::transformeFonction(std::string& expr)
{
    auto p = std::make_shared<mu::Parser>();
    auto x = std::make_shared<double>(0);
    
    p->DefineVar("x", x.get());
    p->SetExpr(expr);

    return [p,x](double val)
    {
        *x = val;
        return p->Eval();
    };
}

std::function<double(double)> Resolution::deriveeNumerique()
{
    double h=1e-7;
    return [this,h](double x)
    {
        return (f(x+h)-f(x-h))/(2*h);
    };
}

void Resolution::continuite()
{
    if(type==POLYNOME || type==EXPONENTIELLE || type==TRIGONOMETRIE)
    {
        std::cout << "Etape 1: Fonction continue" << std::endl;
        return;
    }

    double n = (b-a)*100;  //nombre de divisions
    double h = (b-a)/n;     //pas entre chaque division
    double somme(0);
    
    // avec xn = a+i*h et xn1 = a+(i+1)*h;
    for(double i=0; i<n; i++)
        somme += std::abs( f(a+(i+1)*h)-f(a+i*h) );

    double moyenne = 10*(somme/n);
    for(double i=0; i<n; i++)
    {
        double fi = f(a+i*h);
        double fi1 = f(a+(i+1)*h);

        if(std::isnan(fi) || std::isinf(fi) || std::isnan(fi1) || std::isinf(fi1) || std::abs(fi1 - fi)>moyenne)
        {
            std::cout << "Etape 1: Fonction discontinue" << std::endl;
            exit(0);
        }
    }
    std::cout << "Etape 1: Fonction continue" << std::endl;
}

void Resolution::monotonie()
{
    if(f(a)*f(b)>0) //TVI
    {
        std::cout << "Etape 2: Fonction monotone --> solution unique" << std::endl;
        exit(0);
    }

    double n = (b-a)*100;
    double h = (b-a)/n;
    double signePrev = (df(a)>0)? 1:-1;

    for(double i=0; i<n; i++)
    {
        double signe = (df(a+i*h)>0)? 1:-1;
        if(signe!=signePrev)
        {
            std::cout << "Etape 2: Fonction pas monotone --> 0 ou plusieurs solutions" << std::endl;
            exit(0);
        }
    }
    std::cout << "Etape 2: Fonction monotone --> solution unique" << std::endl;
}

double Resolution::methDichotomie()
{
    double eps=1e-8;
    double a2(a), b2(b);
    while((b2-a2)/2>eps)
    {
        double m=(a2+b2)/2;
        if(f(m)==0)
            return m;
        if(f(a2)*f(m)<0)     // solution dans [a,m]
            b2=m;
        else    //f(a)*f(m)>0 --> solution dans l'autre moitié [m,b]
            a2=m;
    }
    return (a2+b2)/2;
}

double Resolution::methNewtonRaphson()
{
    double xn=(a+b)/2; //initialisation de x0
    double eps=1e-8;
    int max=100; //pour éviter une boucle infinie

    for(int i=0; i<max; i++)
    {
        if(std::abs(df(xn))<1e-12)
        {
            std::cout << "Dérivée nulle, méthode de Newton-Raphson impossible." << std::endl;
            exit(0);
        }

        double xn1 = xn-(f(xn)/df(xn));
        if(std::abs(xn1-xn)<eps)
        {
            return xn1;
        }
        xn=xn1;
    }
    
    std::cout << "Pas de solution trouvée." << std::endl;
    exit(0);
}

Resolution::~Resolution() {}