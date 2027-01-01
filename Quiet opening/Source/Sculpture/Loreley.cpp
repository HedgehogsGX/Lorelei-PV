// Reinterpretation of Mariano Pinton's seated Loreley in stone, 1979.
// Modelling studies and real monument references are listed in the project notes.
#include "Chisel.h"
#include "Visage.h"
#include "Contour.h"
#include "Stone.h"
#include "Folds.h"
#include "Drapery.h"
#include "Block.h"
int main(int argc,char**argv){
    if(argc<4){fprintf(stderr,"Usage: sculpt destination.mesh pitch sampleCount [weather]\n");return 1;}
    float resolution=atof(argv[2]);int directions=atoi(argv[3]);
    auto start=chrono::steady_clock::now();
    Model m;
    {
        Grid g(resolution);
        pedestal(g);skirt(g);bodice(g);visage(g);tresses(g);parting(g);cloth(g);hand(g);
        g.extract(m);
    }
    m.relax(3);m.softenLocks();
    wear(m,argc>=5?atof(argv[4]):1.f);
    bake(m,directions);
    m.save(argv[1]);
    printf("Elapsed %.1f s\n",chrono::duration<double>(chrono::steady_clock::now()-start).count());
}
