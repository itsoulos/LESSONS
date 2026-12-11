#ifndef DEMETHOD_H
#define DEMETHOD_H
# include "problem.h"
# include "collection.h"
# include "gradientwithls.h"
class DeMethod
{
private:
    Problem *myProblem;
    Collection agent;
    int NP;
    double F;
    double CR;
    int maxiters;
    int iter;
    Data bestx;
    double besty;
    string fmethod;//available values: constant, random, ali

    string selectMethod;//available values: random,tournament
public:
    DeMethod(Problem *p);
    void    setNP(int n);

    void setfmethod(string s);
    string getfmethod() const;
    double computeF();//upologizei tin parameter F.

    void setselectmethod(string s);
    string getselectmethod() const;
    int  getTournament();//tournament selection

    int     getNP() const;
    void    setF(double f);
    double  getF() const;
    void    setCR(double c);
    double  getCR() const;
    void    setMaxiters(int i);
    int     getMaxiters() const;
    Data    getBestx();
    double  getBesty();
    bool Terminated();
    void Step();
    void Solve();
    ~DeMethod();
};

#endif // DEMETHOD_H
