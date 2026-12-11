#ifndef PSOMETHOD_H
#define PSOMETHOD_H
# include "problem.h"
# include "collection.h"
# include "gradientwithls.h"
class PsoMethod
{
private:
    Problem *myProblem;
    Collection particle;
    Collection  bestParticle;
    Collection velocity;
    int     particleCount;
    double inertia;
    int     iter;
    int     maxiters;
    Data    bestx;
    double  besty;

    //for termination
    string terminationMethod;//values: kan, similarity
    //for KAN CRITERION
    int w,t;
    Collection minima;
    //for similarity criterion
    double oldBest;
    const int similarity_max=10;
    int   similarity_count=0;
public:
    PsoMethod(Problem *p);

    void    setTerminationMethod(string s);
    string  getTerminationMethod() const;

    void    setMaxiters(int i);
    int     getMaxiters() const;
    void    setParticleCount(int c);
    int     getParticleCount() const;
    Data    getBestx();
    double  getBesty();
    bool    Terminated();
    void    Step();
    void    Solve();

    void localSearch(Data &x,double &y);
    ~PsoMethod();
};

#endif // PSOMETHOD_H
