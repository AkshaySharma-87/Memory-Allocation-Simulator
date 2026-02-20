# include "../include/memory.h"

int totalStepsFirstFit = 0;
int totalStepsBestFit = 0;
int totalStepsWorstFit = 0;
int failedAllocationsFirstFit=0;
int failedAllocationsBestFit=0;
int failedAllocationsWorstFit=0;


int allocationCountFirstFit = 0;
int allocationCountBestFit = 0;
int allocationCountWorstFit = 0;


void InitializeMemory(struct memoryblock **p,int size){

    *p = (struct memoryblock*) malloc(sizeof(struct memoryblock));

       if (*p == NULL) {
        printf("Memory allocation failed\n");
        return;
    }

  (*p)->start =0;
  (*p)->size=size;
  (*p)->isFree=1;
 (*p)->ProcessId=-1;
 (*p)->next=NULL;
}

void DisplayMemory(struct memoryblock *p){

    if(p == NULL){
        printf("No memory initialized\n");
        return;
    }
    struct memoryblock *temp = p;

    while(temp != NULL){
        if(temp->isFree)
            printf("[FREE | size=%d] ", temp->size);
        else
            printf("[P%d | size=%d] ", temp->ProcessId, temp->size);

        temp = temp->next;  // MOVE FORWARD
    }
    printf("\n");
}

int firstfit(struct memoryblock **p,int PID,int reqsize){

    struct memoryblock *temp=*p;
    int steps=0;
    while(temp){
        steps++;
        if(temp->isFree && temp->size>=reqsize){

            if(temp->size==reqsize){
                temp->isFree=0;
                temp->ProcessId=PID;
            }

            else{

            struct memoryblock * temp1=(struct memoryblock *)malloc(sizeof(struct memoryblock));
            temp1->start=temp->start+reqsize;
            temp1->isFree=1;
            temp1->size=temp->size-reqsize;
          temp->size=reqsize;
          temp1->next=temp->next;  
            temp->next=temp1; 
            temp->isFree=0;   
            temp1->ProcessId=-1;
            temp->ProcessId=PID;
        }
        totalStepsFirstFit+=steps;
        allocationCountFirstFit++;
        return 1;
    }
    temp=temp->next;
    }
    failedAllocationsFirstFit++;
  return 0;


}
void resetStats()
{
    totalStepsFirstFit = 0;
    allocationCountFirstFit = 0;
    totalStepsBestFit = 0;
    allocationCountBestFit = 0;
    totalStepsWorstFit = 0;
    allocationCountWorstFit = 0;
    failedAllocationsBestFit=0;
   failedAllocationsFirstFit=0;
   failedAllocationsWorstFit=0;
}


void freememory(struct memoryblock **p, int id)
{
    struct memoryblock *temp = *p;

    while (temp)
    {
        if (!temp->isFree && temp->ProcessId == id)
        {
            temp->isFree = 1;
            temp->ProcessId = 0;
            return;
        }

        temp = temp->next;
    }

    printf("Block with id %d not found.\n", id);
}


int givesize(struct memoryblock **p){
    struct memoryblock *temp=*p;
    int mergedsize=0;
    while(temp){
        if(temp->isFree==1){
            mergedsize+=temp->size;
        }
        temp=temp->next;
    }
    return mergedsize;
}

void mergeblocks(struct memoryblock **p){

struct memoryblock *temp=*p;
struct memoryblock *temp1=NULL;
struct memoryblock *temp2=NULL;
  int mergedsize=givesize(p);
  
  struct memoryblock *temp4=(struct memoryblock *)malloc(sizeof(struct memoryblock));
  while(temp){
      temp2=temp1;
      temp1=temp;
      temp=temp->next;
    }
 temp2->next=temp4;
 temp4->size=mergedsize;
 temp4->isFree=1;
 temp4->next=NULL;
 
}

void mergeblocks2(struct memoryblock **p)
{
    struct memoryblock *temp = *p;

    while (temp && temp->next)
    {
        if (temp->isFree && temp->next->isFree)
        {
            struct memoryblock *t = temp->next;

            temp->size += t->size;

            temp->next = t->next;
            free(t);
        }
        else
        {
          
            temp = temp->next;
        }
    }
}
int bestfit(struct memoryblock **p,int PID,int reqsize){
   int steps=0;
    struct memoryblock *temp=*p;
    struct memoryblock * bestBlock=NULL;
    int minDifference=__INT_MAX__;
    while(temp){
        steps++;
        if(temp->isFree&& temp->size>=reqsize){
            int difference =temp->size-reqsize;
            if(minDifference>difference) {
                minDifference=difference;
                bestBlock=temp;
            }
        }
        temp=temp->next;
        }
        
        if(bestBlock == NULL){
            failedAllocationsBestFit++;
            return 0;
        }
       totalStepsBestFit+=steps;
        allocationCountBestFit++;    
if(minDifference==0){
    bestBlock->size=reqsize;
    bestBlock->isFree=0;
    bestBlock->ProcessId=PID;
    return 1;
}

struct memoryblock * temp1=(struct memoryblock *)malloc(sizeof( struct memoryblock));

 temp1->next=bestBlock->next;
 temp1->isFree=1;
 temp1->start=bestBlock->start+reqsize;
 temp1->size=bestBlock->size-reqsize;
 bestBlock->size = reqsize;
bestBlock->next=temp1;
 bestBlock->isFree=0;
 bestBlock->ProcessId=PID;
 temp1->ProcessId=-1;
 return 1;
    }

int worstfit(struct memoryblock **p,int PID,int reqsize){
        int steps=0;
         struct memoryblock *temp=*p;
    struct memoryblock * bestBlock=NULL;
    int maxDifference=-1;
    while(temp){
        steps++;
        if(temp->isFree&& temp->size>=reqsize){
            int difference =temp->size-reqsize;
            if(maxDifference<difference) {
                maxDifference=difference;
                bestBlock=temp;
            }
        }
        temp=temp->next;
    }
    if(bestBlock == NULL){
        failedAllocationsWorstFit++;
        return 0;
    }
    totalStepsWorstFit+=steps;
    allocationCountWorstFit++;
if(maxDifference==0){
    bestBlock->size=reqsize;
    bestBlock->isFree=0;
    bestBlock->ProcessId=PID;
    return 1 ;
}

struct memoryblock * temp1=(struct memoryblock *)malloc(sizeof( struct memoryblock));

 temp1->next=bestBlock->next;
 temp1->isFree=1;
 temp1->start=bestBlock->start+reqsize;
 temp1->size=bestBlock->size-reqsize;
 bestBlock->size = reqsize;
bestBlock->next=temp1;
 bestBlock->isFree=0;
 bestBlock->ProcessId=PID;
 temp1->ProcessId=-1;
return 1;
    }

int totalFreememory(struct memoryblock *p){
    int total=0;
    struct memoryblock *temp=p;
    while(temp){
        if(temp->isFree){
            total+=temp->size;
        }
        temp=temp->next;
    }
    return total;
}
 
struct memoryblock * LargestFreeBlock(struct memoryblock *p){

    struct memoryblock *LargestBlock=NULL;
    int MAXSIZE=-1;

    struct memoryblock *temp=p;
    while(temp){
        if(temp->isFree){
            int size=temp->size;
            if(MAXSIZE<size){
                MAXSIZE=size;
                LargestBlock=temp;
            }
        }
        temp=temp->next;
    }
return LargestBlock;
}
int FreeBlocks(struct memoryblock *p){
int FREEBLOCKS=0;
while(p){
    if(p->isFree){
        FREEBLOCKS++;
    }
    p=p->next;
}
return FREEBLOCKS;
}
int ExternalFrag(struct memoryblock *p){
    struct memoryblock *largest=LargestFreeBlock(p);

    if(largest==NULL){
        return 0;
    }
  return  totalFreememory(p)- largest->size;

}
void destroymemory(struct memoryblock **p){
    struct memoryblock *temp=*p;
    struct memoryblock *next=NULL;
    while(temp){
        next=temp->next;
        free(temp);
        temp=next;
    }
*p=NULL;
}
void showPerformance()
{
    printf("\n------ Performance Analysis ------\n");
    printf("%-15s %-15s\n", "Strategy", "Avg Steps");
    printf("----------------------------------\n");

    if (allocationCountFirstFit > 0)
        printf("%-15s %-15.2f\n", "First Fit",
               (float)totalStepsFirstFit / allocationCountFirstFit);
    else
        printf("%-15s %-15s\n", "First Fit", "N/A");

    if (allocationCountBestFit > 0)
        printf("%-15s %-15.2f\n", "Best Fit",
               (float)totalStepsBestFit / allocationCountBestFit);
    else
        printf("%-15s %-15s\n", "Best Fit", "N/A");

    if (allocationCountWorstFit > 0)
        printf("%-15s %-15.2f\n", "Worst Fit",
               (float)totalStepsWorstFit / allocationCountWorstFit);
    else
        printf("%-15s %-15s\n", "Worst Fit", "N/A");
    
     if(failedAllocationsFirstFit>0){
        printf("%-15s %-15d\n","FailedFirstFit",failedAllocationsFirstFit);
     }   
     else{
        printf("%-15s %-15s\n","FailedFirstFit","N/A");
     }

     if(failedAllocationsWorstFit>0){
        printf("%-15s %-15d\n","FailedWorstFit",failedAllocationsWorstFit);
     }   
     else{
        printf("%-15s %-15s\n","FailedWorstFit","N/A");
     }

     if(failedAllocationsBestFit>0){
        printf("%-15s %-15d\n","FailedBestFit",failedAllocationsBestFit);
     }   
     else{
        printf("%-15s %-15s\n","FailedBestFit","N/A");
     }



    printf("----------------------------------\n");
}

void showFullStatistics(struct memoryblock *p)
{
    if (p == NULL)
    {
        printf("Memory not initialized\n");
        return;
    }

    printf("\n------ Memory Statistics ------\n");

    printf("Total Free Memory: %d\n", totalFreememory(p));
    printf("Number of Free Blocks: %d\n", FreeBlocks(p));

    struct memoryblock *largest = LargestFreeBlock(p);

    if (largest)
        printf("Largest Free Block: %d\n", largest->size);
    else
        printf("Largest Free Block: 0\n");

    printf("External Fragmentation: %d\n", ExternalFrag(p));

    showPerformance();

}


    