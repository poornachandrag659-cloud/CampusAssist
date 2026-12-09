/* Optional microbenchmark: gcc -O2 benchmark.c -o benchmark */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define H 2003
static int table[H], ids[1000];
int main(void){
  const int sizes[]={100,500,1000};
  for(int z=0;z<3;z++){
    int n=sizes[z]; for(int i=0;i<H;i++)table[i]=-1;
    for(int i=0;i<n;i++){ids[i]=10000+i;int h=ids[i]%H;while(table[h]!=-1)h=(h+1)%H;table[h]=ids[i];}
    volatile int sink=0; clock_t a=clock();
    for(int r=0;r<100000;r++){int id=ids[r%n],h=id%H;while(table[h]!=-1&&table[h]!=id)h=(h+1)%H;sink+=table[h];}
    double us=1e6*(clock()-a)/CLOCKS_PER_SEC/100000.0;
    printf("n=%d hash successful lookup avg %.4f us (sink=%d)\\n",n,us,sink);
  }
  return 0;
}