#define main triage_main
#include "../triage.c"
#undef main
static int valid(Heap*h){for(int i=1;i<h->size;i++)if(higherPriority(&h->data[i],&h->data[(i-1)/2]))return 0;return 1;}
int main(void){
  srand(7); long ops=0;
  for(int round=0;round<2000;round++){
    Heap h; heapInit(&h);
    for(int k=0;k<400;k++){
      int op=rand()%5, id=1+rand()%80, sev=1+rand()%5, old; Patient p;
      if(op<2) admitPatient(&h,id,"X",sev);
      else if(op==2) treatNext(&h,&p);
      else if(op==3) changeSeverity(&h,id,sev,&old);
      else removeById(&h,id,&p);
      ops++;
      if(!valid(&h)){printf("INVARIANT BROKEN\n");return 1;}
    }
    /* drain: must come out sorted */
    Patient prev,cur; int first=1;
    while(treatNext(&h,&cur)==0){ if(!first && higherPriority(&cur,&prev)){printf("ORDER BROKEN\n");return 1;} prev=cur; first=0; }
  }
  printf("PASS: %ld random ops, heap invariant + drain order OK\n",ops); return 0;
}
