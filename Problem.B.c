#include <stdio.h>
#include <stdlib.h>

typedef struct {
  long long s, e;
} Bus;

int main() {
  int N,M,K;
  scanf("%d %d %d", &N, &M, &K);

  Bus *classes = malloc(sizeof(Bus) * N);
  for (int i=0; i < N; i++) {
    scanf("%lld %lld", &classes[i].s, &classes[i].e);
  }

  Bus *toHSSC = malloc(sizeof(Bus) * M);
  for (int i=0; i < M; i++) {
    scanf("%lld %lld", &toHSSC[i].s, &toHSSC[i].e);
  }

  Bus *toNSC = malloc(sizeof(Bus) * K);
  for (int i=0; i < K; i++) {
    scanf("%lld %lld", &toNSC[i].s, &toNSC[i].e);
  }

  long long *minArrHSSC = malloc(sizeof(long long) * M);
  minArrHSSC[M-1] = toHSSC[M-1].e;
  for (int i= M - 2; i >= 0; i--) {
    minArrHSSC[i] = toHSSC[i].e < minArrHSSC[i+1] ? toHSSC[i].e : minArrHSSC[i+1];
  } //sorting bus arrival time to HSSC

  long long *minArrNSC = malloc(sizeof(long long) * K);
  minArrNSC[M-1] = toNSC[M-1].e;
  for (int i=M-2; i >= 0; i--) {
    minArrNSC[i] = toNSC[i].e < minArrNSC[i+1] ? toNSC[i].e : minArrNSC[i+1];
  } // sorting bus arrival time to NSC

  int count = 0;

  //check gap between each classes
  for (int i=0; i < N - 1; i++) {
    long long gapStart = classes[i].e;
    long long gapEnd = classes[i+1].s;

    //binary seach: first NSC to HSSC bus departing >= gapStart
    int low = 0, high = M - 1, busIdx = -1; //search range and busIdx if found
    while (low <= high) {
      int mid = (low + high) / 2;
  
      if (toHSSC[mid].s >= gapStart) { //middle satisfies
        busIdx = mid; //save it as the answer
        high = mid - 1; //maybe lower half satisfies too
      }
      else {
        low = mid + 1; //it must be in the higher half
      }
    }

    if (busIdx == -1) continue;

    long long arriveHSSC = minArrHSSC[busIdx];

    //Binary search first HSSC->NSC bus departure time >= arriveHSSC
    low = 0; high = K - 1;
    int retIdx = -1;
    
    while (low <= high) {
      int mid = (low + high) / 2;
  
      if (toNSC[mid].s >= arriveHSSC) {
        retIdx = mid;
        high = mid - 1;
      }
      else {
        low = mid + 1;
      }
    }

    if (retIdx == -1) continue;

    long long arrivalNSC = minArrNSC[retIdx];

    if (arrivalNSC <= gapEnd) {
      count += 1;
    }
  }

  printf("%d", count);
  return 0;
}