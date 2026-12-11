#include "demethod.h"

DeMethod::DeMethod(Problem *p)
{
    myProblem = p;
    NP = 10 * p->getDimension();
    F=0.8;
    CR=0.9;
    maxiters = 1000;
    fmethod = "constant";
    selectMethod = "random";
}

void    DeMethod::setfmethod(string s)
{
    fmethod = s;
}

string DeMethod::getfmethod() const
{
    return fmethod;
}

double  DeMethod::computeF()
{
    if(fmethod == "constant")
    {
        return F;
    }
    else
    if(fmethod == "random")
    {
        double R=rand()*1.0/RAND_MAX;
        return 0.5 +2*R;
    }
    else
    {
        double fmax,fmin;
          agent.getBestWorstValues(fmin,fmax);
        if(fabs(fmax/fmin)<=1)
              return 1.0-fabs(fmax/fmin);
        else
            return 1.0-fabs(fmin/fmax);
    }
}

void    DeMethod::setNP(int n)
{
    if(n>0) NP = n;
}

int     DeMethod::getNP() const
{
    return NP;
}

void    DeMethod::setF(double f)
{
    if(f>0) F = f;
}

double  DeMethod::getF() const
{
    return F;
}

void    DeMethod::setCR(double c)
{
    if(c>0 && c<1) CR = c;
}

double  DeMethod::getCR() const
{
    return CR;
}

bool DeMethod::Terminated()
{
    printf("DE. ITER=%4d BESTVALUE=%20.10lg\n",iter,besty);
    double miny,maxy;
    agent.getBestWorstValues(miny,maxy);
    return iter>=maxiters || fabs(maxy-miny)<1e-4;
}


void    DeMethod::setselectmethod(string s)
{
    selectMethod=s;
}

string DeMethod::getselectmethod() const
{
    return selectMethod;
}


int  DeMethod::getTournament()
{
    const int tournament_size=5;
    int i;
    int pos  =-1;
    double value = 1e+100;
    for(int i=1;i<=tournament_size;i++)
    {
        int random_pos = rand() % NP;
        Data x;
        double y;
        agent.getPoint(random_pos,x,y);
        if(y<value)
        {
            pos = random_pos;
            value = y;
        }
    }
    return pos;
}

void DeMethod::Step()
{
   ++iter;
   for(int i=0;i<NP;i++)
   {
       F=computeF();
       Data x;
       double y;
       agent.getPoint(i,x,y);
       int randomA,randomB,randomC;
       if(selectMethod=="random")
       {
        do
        {
           randomA = rand() % NP;
           randomB = rand() % NP;
           randomC = rand() % NP;
        }while(randomA == randomB || randomB == randomC || randomA == randomC);
       }
       else
       {
           do
           {
               randomA = getTournament();
               randomB = getTournament();
               randomC = getTournament();
           }while(randomA == randomB || randomB == randomC || randomA == randomC);

       }
       Data xa,xb,xc;
       double ya,yb,yc;
       agent.getPoint(randomA,xa,ya);
       agent.getPoint(randomB,xb,yb);
       agent.getPoint(randomC,xc,yc);
       int R = rand() % myProblem->getDimension();
       Data trialx = x;
       for(int j=0;j<myProblem->getDimension();j++)
       {
           double rj = rand() *1.0/RAND_MAX;
           if(rj<CR || j==R)
           {
                trialx[j]=xa[j]+F*(xb[j]-xc[j]);
           }
           else trialx[j]=x[j];
       }
        if(!myProblem->isPointIn(trialx)) trialx = x;
        double ft = myProblem->statFunmin(trialx);
        if(ft<y)
        {
            agent.replacePoint(i,trialx,ft);
            if(ft<besty)
            {
                besty = ft;
                bestx = trialx;
            }
        }
   }
}

void DeMethod::Solve()
{
    iter = 0;

    //sampling
    for(int i=0;i<NP;i++)
    {
        Data x= myProblem->getSample();
        double y = myProblem->statFunmin(x);
        if(i==0 || y<besty)
        {
            besty = y;
            bestx = x;
        }
        agent.addPoint(x,y);
    }
    do
    {
        Step();

    }while(!Terminated());
    //apply a local search to the best point
    GradientWithLS gd(myProblem);
    gd.setLineSearch("armijo");
    gd.setPoint(bestx,besty);
    gd.Solve();
    bestx = gd.getBestx();
    besty = gd.getBesty();
}

void    DeMethod::setMaxiters(int i)
{
    if(i>0) maxiters =i;
}

int     DeMethod::getMaxiters() const
{
    return maxiters;
}

Data    DeMethod::getBestx()
{
    return bestx;
}

double  DeMethod::getBesty()
{
    return besty;
}

DeMethod::~DeMethod()
{

}
