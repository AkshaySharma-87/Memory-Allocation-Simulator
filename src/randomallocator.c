#include "../include/randomallocator.h"

void AddPid(int activePids[],int *activecount,int currentId ){
 activePids[*activecount] = currentId;
(*activecount)++;
}
void removePid(int activePids[],int *activecount,int index){
    activePids[index]=activePids[*activecount-1];
    (*activecount)--;
}
void simulateWorkLoad(struct memoryblock **p,int operations,int strategytype){
    int currentPID=1;   
    int activePIDs[operations];
    int activecount=0;
for(int i=0;i<operations;i++){

    int random=rand()%100;
  int size = (rand()%200) + 10;
    if(strategytype==1){
        if(random<50){
            if(firstfit(p,currentPID,size)){
                AddPid(activePIDs,&activecount,currentPID);
              currentPID++;
            }
        }
        else{
            if(activecount>0){
            int index=rand()%activecount;
            int PidToFree=activePIDs[index];
            freememory(p,PidToFree);
            removePid(activePIDs,&activecount,index);
        }
    }
    }
   else if(strategytype==2){
         if(random<50){
            if(bestfit(p,currentPID,size)){
                AddPid(activePIDs,&activecount,currentPID);
              currentPID++;
            }
        }
        else{
            if(activecount>0){
            int index=rand()%activecount;
            int PidToFree=activePIDs[index];
            freememory(p,PidToFree);
            removePid(activePIDs,&activecount,index);
        }
    }
       
    }

   else if(strategytype==3){
     if(random<50){
            if(worstfit(p,currentPID,size)){
                AddPid(activePIDs,&activecount,currentPID);
              currentPID++;
            }
        }
        else{
            if(activecount>0){
            int index=rand()%activecount;
            int PidToFree=activePIDs[index];
            freememory(p,PidToFree);
            removePid(activePIDs,&activecount,index);
        }
    }
    
    }
  
else{
    printf("Invalid selection");
    break;
}
   
    
}
}

void runExperiment(struct memoryblock **p,int memorysize,int operations){

resetStats();
destroymemory(p);
InitializeMemory(p,memorysize);
simulateWorkLoad(p,operations,1);

destroymemory(p);
InitializeMemory(p,memorysize);
simulateWorkLoad(p,operations,2);

destroymemory(p);
InitializeMemory(p,memorysize);
simulateWorkLoad(p,operations,3);

showFullStatistics(*p);

}