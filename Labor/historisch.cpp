// Compare identical physical starts to 0.7.0 in a separate run, without altering the release.
#define main runSeries
#include "matrix.cpp"
#undef main
int main(int argc,char** argv){
    labFixedStarts=true;
    return runSeries(argc,argv);
}
