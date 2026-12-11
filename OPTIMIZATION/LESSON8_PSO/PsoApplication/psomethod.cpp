#include "psomethod.h"

PsoMethod::PsoMethod(Problem *p)
{
    myProblem = p;
    maxiters = 1000;
    particleCount = 500;
    terminationMethod="kan";
}

void    PsoMethod::setTerminationMethod(string s)
{
    terminationMethod=s;
}

string  PsoMethod::getTerminationMethod() const
{
    return terminationMethod;
}

void    PsoMethod::setParticleCount(int c)
{
    if(c>0) particleCount = c;
}

int     PsoMethod::getParticleCount() const
{
    return particleCount;
}

void    PsoMethod::setMaxiters(int i)
{
    if(i>0) maxiters = i;
}

int     PsoMethod::getMaxiters() const
{
    return maxiters;
}

Data    PsoMethod::getBestx()
{
    return bestx;
}

double  PsoMethod::getBesty()
{
    return besty;
}

bool    PsoMethod::Terminated()
{
    localSearch(bestx,besty);
    minima.addPoint(bestx,besty);
    if(terminationMethod=="kan")
    {
    w = minima.getSize();
    t++;
    double west = w *(t-1.0)/(t-w-2.0);

    return (iter>=maxiters ||  fabs(w-west<0.5));
    }
    else //similarity
    {
        if(besty<oldBest)
        {
            oldBest = besty;
            similarity_count = 0;
        }
        else
        {
            similarity_count++;
        }
        return (iter>=maxiters || similarity_count>=similarity_max);
    }
}

void    PsoMethod::Step()
{
    iter++;
    for(int i=0;i<particleCount;i++)
    {
        Data x;
        double y;
        particle.getPoint(i,x,y);
        Data vx;
        double vy;
        velocity.getPoint(i,vx,vy);
        Data bx;
        double by;
        bestParticle.getPoint(i,bx,by);
        int n = myProblem->getDimension();
        inertia =0.5 + (rand()*1.0/RAND_MAX)/2.0;

        for(int j=0;j<n;j++)
        {
            double r1 = rand() *1.0/RAND_MAX;
            double r2 = rand() *1.0/RAND_MAX;
            vx[j]=inertia * vx[j]+r1 * (bx[j]-x[j])+r2*(bestx[j]-x[j]);
        }

        //isos prepei na kanonikopoiithei i taxytita?
        for(int j=0;j<n;j++)
          {
            x[j]=x[j]+vx[j];
        }
        if(!myProblem->isPointIn(x)) continue; //skip
        velocity.replacePoint(i,vx,vy);
        y = myProblem->statFunmin(x);
        particle.replacePoint(i,x,y);
        if(y<by)
        {
            bestParticle.replacePoint(i,x,y);
        }
        if(y<besty)
        {
            bestx  = x ;
            besty  = y;
        }
    }
}

void    PsoMethod::Solve()
{
    iter = 0;
    t = 0;
    w = 0;
    similarity_count=0;
    oldBest=1e+100;
    for(int i=0;i<particleCount;i++)
    {
        Data x= myProblem->getSample();
        double y = myProblem->statFunmin(x);
        particle.addPoint(x,y);
        bestParticle.addPoint(x,y);
        if(i==0 || y<besty)
        {
            bestx = x;
            besty = y;
        }
        Data zero=x;

        for(int j=0;j<x.size();j++)
            zero[j]=rand()*1.0/RAND_MAX;
        double yzero =0;
        velocity.addPoint(zero,yzero);
    }
    do
    {
        Step();
    }while(!Terminated());
    //apply a local search to the best point
    localSearch(bestx,besty);
}

void    PsoMethod::localSearch(Data &x,double &y)
{
    GradientWithLS gd(myProblem);
    gd.setLineSearch("armijo");
    gd.setPoint(x,y);
    gd.Solve();
    x = gd.getBestx();
    y = gd.getBesty();
}
PsoMethod::~PsoMethod()
{
    //nothing here
}
