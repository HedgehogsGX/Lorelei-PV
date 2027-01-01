#pragma once
void pedestal(Grid&g){
    // Battered limestone. The upright follows the figure partway up the back,
    // broadening into the uncoursed, point-chiselled plinth.
    g.ball(V{.06,-13.82,.171},V{4.079,3.171,3.673},.23f,V{.031,-.062,.026},false,4);
    g.ball(V{-.052,-10.438,.103},V{3.746,3.533,3.416},.261f,V{.112,.023,-.088},false,4);
    g.ball(V{.041,-7.291,.311},V{2.913,3.21,2.61},.34f,V{-.063,-.084,.027});
    g.ball(V{.091,-5.124,-.863},V{2.237,3.397,1.711},.269f);
    g.ball(V{-2.357,-7.216,.721},V{1.032,1.531,1.693},.122f,V{.081,.16,-.22},false,4);
    g.ball(V{2.394,-6.011,.379},V{.762,2.156,1.414},.262f,V{-.231,-.126,.159});
    g.ball(V{-2.042,-9.216,2.441},V{1.442,1.56,1.727},.097f,V{.28,.034,-.051},false,4);
    g.ball(V{2.066,-10.11,2.341},V{1.704,2.051,1.647},.124f,V{.15,.101,.11},false,4);
    g.ball(V{.064,-15.941,.114},V{4.289,1.193,3.66},.296f,V{.045,.007,.041},false,4);
    for(float s:{-1.f,1.f}){
        g.stroke({{s*1.438f,-2.64f,-.812f,.531f},{s*1.689f,-3.286f,-.626f,.68f},
            {s*2.121f,-5.259f,-.372f,.747f},{s*2.24f,-6.221f,.144f,.713f},
            {s*2.666f,-7.67f,.461f,.748f}},.157f);
    }
    // Inclined chisel marks and folds implied in unfinished stone.
    for(int j=0;j<162;j++){
        int id=j*17+1;
        float x=3.52f*random1(id),y=-12.724f+3.49f*random1(id+1);
        if(y>-12.09f&&x>-.969f&&x<.228f)continue;
        float w=.193f+.14f*random1(id+3);
        detail(g,{{x-w,y-.127f,.027f},{x-.097f,y-.053f,.056f+.038f*random1(id+2)},
                   {x+.071f,y+.047f,.09f},{x+w,y+.073f+.109f*random1(id+6),.034f}},
                   -.121f-.064f*random1(id+7));
    }
    g.box(V{-5.9,-18.6,-4.21},V{5.9,-16.5,6.6},[](V p,float&d){d=max(d,-16.804f-p.y);});
}
