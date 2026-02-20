#include <stdio.h>
#include "include/memory.h"
#include "include/randomallocator.h"

int main()
{
 srand(time(NULL));   
    struct memoryblock *p = NULL;
    int choice;
    int PID;
    int size;
    int strategy;
    int operations;
    do
    {
        printf("\n------ Memory Allocator ------\n");
        printf("1. Initialize Memory\n");
        printf("2. First Fit Allocation\n");
        printf("3. Free Memory\n");
        printf("4. Worst Fit Allocation\n");
        printf("5. Merge Free Blocks\n");
        printf("6. Display Memory\n");
        printf("7. totalFreememory\n");
        printf("8. LargestFreeBlock\n");
        printf("9.ExternalFrag\n");
        printf("10. showFullstatistics\n");
        printf("11. Best fit\n");
        printf("12.RandomAllocator\n");
        printf("13. runExperiment\n");
        printf("0. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Enter total memory size: ");
            scanf("%d", &size);
            InitializeMemory(&p, size);
            break;

        case 2:
            printf("Enter Process ID: ");
            scanf("%d", &PID);
            printf("Enter memory size required: ");
            scanf("%d", &size);
            firstfit(&p, PID, size);
            break;

        case 3:
            printf("Enter Process ID to free: ");
            scanf("%d", &PID);
            freememory(&p, PID);
            break;

        case 4:
            printf("Enter Process ID: ");
            scanf("%d", &PID);
            printf("Enter memory size required: ");
            scanf("%d", &size);
            worstfit(&p, PID, size);
            break;

        case 5:
            mergeblocks2(&p);
            printf("Free blocks merged.\n");
            break;

        case 6:
            DisplayMemory(p);
            break;
        
        case 7:
            
         if(p == NULL){
        printf("Memory not initialized\n");
        break;
    }
    printf("Total Free Memory: %d\n", totalFreememory(p));
    break;

            case 8:
            if(p == NULL){
        printf("Memory not initialized\n");
        break;
    }
    {
        struct memoryblock *largest = LargestFreeBlock(p);
        if(largest)
            printf("Largest Free Block Size: %d\n", largest->size);
        else
            printf("No free blocks available\n");
    }
    break;

            case 9:
           if(p == NULL){
        printf("Memory not initialized\n");
        break;
    }
    printf("External Fragmentation: %d\n", ExternalFrag(p));
            break;

            case 10:
            showFullStatistics(p);
            break;
            
            case 11:
            printf("Enter Process ID: ");
            scanf("%d",&PID);
            printf("Enter memory size required: ");
            scanf("%d",&size);
            bestfit(&p,PID,size);
            break;

            case 12:
            resetStats();
            destroymemory(&p);
            printf("Enter the size:\n");
        scanf("%d",&size);
            InitializeMemory(&p, size);
            printf("Enter your strategy:\n");
            scanf("%d",&strategy);
            printf("Enter the number of operations");
            scanf("%d",&operations);
        simulateWorkLoad(&p,operations,strategy);
        showPerformance();
        break;

        case 13:
        printf("Enter the memory size:");
        int memorysize;
        scanf("%d",&memorysize);
        int operations;
        printf("Enter number of operations:");
        scanf("%d",&operations);
        runExperiment(&p,memorysize,operations);
        break;

        case 0:
            printf("Exiting...\n");
            break;

        default:
            printf("Invalid choice. Try again.\n");
        }

    } while (choice != 0);

    return 0;
}

