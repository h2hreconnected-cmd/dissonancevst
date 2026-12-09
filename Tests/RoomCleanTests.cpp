#include "../Source/DSP/RoomClean.h"
#include <iostream>
int main(){triada::RoomClean r;r.reset();float a[512]{};float* b[]={a};for(int k=0;k<20;++k){for(int i=0;i<512;++i)a[i]=.01f*std::sin((k*512+i)*.13f);r.process(b,1,512,true,6,1,.8,1,false);}if(r.frames!=20)return 1;for(int k=0;k<20;++k){for(int i=0;i<512;++i)a[i]=.01f*std::sin((k*512+i)*.13f);r.process(b,1,512,false,6,1,.8,1,false);for(float x:a)if(!std::isfinite(x))return 2;}std::cout<<"ROOM CLEAN smoke test passed\n";}
