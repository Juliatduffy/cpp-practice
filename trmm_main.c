// Use "cc -O3 -fopenmp" to compile

#include <math.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <unistd.h>
#ifndef N
#define N (1024)
#endif
#define NTrials (10)
#define threshold (0.0000001)

int compare(int n, float wref[][n], float w[][n], int numt);
void trmm_ref(int n, float *__restrict__ a, float *__restrict__ b,
                 float *__restrict__ c);
void trmm_par(int n, float *__restrict__ a, float *__restrict__ b,
                float *__restrict__ c);

float c[N][N], b[N][N], a[N][N], cc[N][N];

int main(int argc, char *argv[])
{
  double tstart,telapsed;
  
  int i,j,k,nt,trial,max_threads,num_cases;
  int nthreads;
  double mint_par,maxt_par;
  double mint_ref,maxt_ref;
  
  printf("Matrix Size = %d; NTrials=%d\n",N,NTrials);
  
  for(i=0;i<N;i++)
   for(j=0;j<N;j++)
   { a[i][j] = 1.1*(2*i+j)/N;
     b[i][j] = 1.2*(i+2*j)/N;
   }
  
  printf("Sequential code performance in GFLOPS");
  mint_ref = 1e9; maxt_ref = 0;
  for(trial=0;trial<NTrials;trial++)
  {
   for(i=0;i<N;i++) for(j=0;j<N;j++) c[i][j] = 0;
   tstart = omp_get_wtime();
   trmm_ref(N, &a[0][0], &b[0][0], &c[0][0]);
   telapsed = omp_get_wtime()-tstart;
   if (telapsed < mint_ref) mint_ref=telapsed;
   if (telapsed > maxt_ref) maxt_ref=telapsed;
  }
  printf(" Min: %.2f; Max: %.2f\n",2.0e-9*N*(N+1)*(N+2)/6/maxt_ref,2.0e-9*N*(N+1)*(N+2)/6/mint_ref);
  
  max_threads = omp_get_max_threads();
  printf("Max Threads (from omp_get_max_threads) = %d\n",max_threads);

  omp_set_num_threads(max_threads);
  mint_par = 1e9; maxt_par = 0;
  for (trial=0;trial<NTrials;trial++)
  {
   for(i=0;i<N;i++) for(j=0;j<N;j++) cc[i][j] = 0;
   tstart = omp_get_wtime();
   trmm_par(N, &a[0][0], &b[0][0], &cc[0][0]);
   telapsed = omp_get_wtime()-tstart;
   if (telapsed < mint_par) mint_par=telapsed;
   if (telapsed > maxt_par) maxt_par=telapsed;
  }
  if (compare(N,c,cc,nthreads) < 0) return(-1);
  printf("Parallel code performance in GFLOPS");
  printf(" Min: %.2f; Max: %.2f\n",2.0e-9*N*(N+1)*(N+2)/6/maxt_par,2.0e-9*N*(N+1)*(N+2)/6/mint_par);
}

int compare(int n, float wref[][n], float w[][n], int numt)
{
  float maxdiff,this_diff;
  int numdiffs;
  int i,j;
  numdiffs = 0;
  maxdiff = 0;
  for (i=0;i<n;i++)
    for (j=0;j<n;j++)
      {
        this_diff = wref[i][j]-w[i][j];
        if (this_diff < 0) this_diff = -1.0*this_diff;
        if (this_diff>threshold)
          { numdiffs++;
            if (this_diff > maxdiff) maxdiff=this_diff;
          }
      }
  if (numdiffs > 0)
  { printf("Error when executing on %d threads; %d Differences found over threshold %f; Max Diff = %f\n",
           numt,numdiffs,threshold,maxdiff);
    return(-1);
  }
  else return(0);
}
