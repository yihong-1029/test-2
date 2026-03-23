/***
 * Demo program to flash an LED attached to GPIO PAD 0.
 * Uses FreeRTOS Task
 * Jon Durrant
 * 15-Aug-2022
 */


#include "pico/stdlib.h"

#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include <stdio.h>

#include "BlinkAgent.h"
#include "BlinkWorker.h"


//Standard Task priority
#define TASK_PRIORITY		( tskIDLE_PRIORITY + 1UL )

//LED PAD to use
#define LED_PAD				0
#define LED1_PAD			2
#define LED2_PAD			3
#define LED3_PAD			4
#define LED4_PAD			5
#define LED5_PAD			6
#define LED6_PAD			7
#define LED7_PAD			8
#define LED8_PAD			9
#define LED9_PAD			10
#define LED10_PAD			11
#define LED11_PAD			12
#define LED12_PAD			13
#define LED13_PAD			14
#define LED14_PAD			15



void runTimeStats(   ){
	TaskStatus_t *pxTaskStatusArray;
	volatile UBaseType_t uxArraySize, x;
	unsigned long ulTotalRunTime;


   // Get number of takss
   uxArraySize = uxTaskGetNumberOfTasks();
   printf("Number of tasks %d\n", uxArraySize);

   //Allocate a TaskStatus_t structure for each task.
   pxTaskStatusArray = (TaskStatus_t *)pvPortMalloc( uxArraySize * sizeof( TaskStatus_t ) );

   if( pxTaskStatusArray != NULL ){
      // Generate raw status information about each task.
      uxArraySize = uxTaskGetSystemState( pxTaskStatusArray,
                                 uxArraySize,
                                 &ulTotalRunTime );

	 // Print stats
	 for( x = 0; x < uxArraySize; x++ )
	 {
		 printf("Task: %d \t cPri:%d \t bPri:%d \t hw:%d \t%s\n",
				pxTaskStatusArray[ x ].xTaskNumber ,
				pxTaskStatusArray[ x ].uxCurrentPriority ,
				pxTaskStatusArray[ x ].uxBasePriority ,
				pxTaskStatusArray[ x ].usStackHighWaterMark ,
				pxTaskStatusArray[ x ].pcTaskName
				);
	 }


      // Free array
      vPortFree( pxTaskStatusArray );
   } else {
	   printf("Failed to allocate space for stats\n");
   }

   //Get heap allocation information
   HeapStats_t heapStats;
   vPortGetHeapStats(&heapStats);
   printf("HEAP avl: %d, blocks %d, alloc: %d, free: %d\n",
		   heapStats.xAvailableHeapSpaceInBytes,
		   heapStats.xNumberOfFreeBlocks,
		   heapStats.xNumberOfSuccessfulAllocations,
		   heapStats.xNumberOfSuccessfulFrees
		   );
}


/***
 * Main task to blink external LED
 * @param params - unused
 */
void mainTask(void *params){
	BlinkAgent blink(LED_PAD);
	BlinkWorker worker1(LED1_PAD);
	BlinkWorker worker2(LED2_PAD);
	BlinkWorker worker3(LED3_PAD);
	BlinkWorker worker4(LED4_PAD);
	BlinkWorker worker5(LED5_PAD);
	BlinkWorker worker6(LED6_PAD);
	BlinkWorker worker7(LED7_PAD);
	BlinkWorker worker8(LED8_PAD);
	BlinkWorker worker9(LED9_PAD);
	BlinkWorker worker10(LED10_PAD);
	BlinkWorker worker11(LED11_PAD);
	BlinkWorker worker12(LED12_PAD);
	BlinkWorker worker13(LED13_PAD);
	BlinkWorker worker14(LED14_PAD);
	
	
	SemaphoreHandle_t sem = xSemaphoreCreateCounting(3, 2);
	worker1.setSemaphore(sem);
	worker2.setSemaphore(sem);
	worker3.setSemaphore(sem);
	worker4.setSemaphore(sem);
	worker5.setSemaphore(sem);
	worker6.setSemaphore(sem);
	worker7.setSemaphore(sem);
	worker8.setSemaphore(sem);
	worker9.setSemaphore(sem);
	worker10.setSemaphore(sem);
	worker11.setSemaphore(sem);
	worker12.setSemaphore(sem);
	worker13.setSemaphore(sem);
	worker14.setSemaphore(sem);

	printf("Main task started\n");

	blink.start("Blink", TASK_PRIORITY);
	worker1.start("Worker 1", TASK_PRIORITY);
	worker2.start("Worker 2", TASK_PRIORITY);
	worker3.start("Worker 3", TASK_PRIORITY);
	worker4.start("Worker 4", TASK_PRIORITY);
	worker5.start("Worker 5", TASK_PRIORITY);
	worker6.start("Worker 6", TASK_PRIORITY);
	worker7.start("Worker 7", TASK_PRIORITY);
	worker8.start("Worker 8", TASK_PRIORITY);
	worker9.start("Worker 9", TASK_PRIORITY);
	worker10.start("Worker 10", TASK_PRIORITY);
	worker11.start("Worker 11", TASK_PRIORITY);
	worker12.start("Worker 12", TASK_PRIORITY);
	worker13.start("Worker 13", TASK_PRIORITY);
	worker14.start("Worker 14", TASK_PRIORITY);

	while (true) { // Loop forever
		runTimeStats();
		vTaskDelay(3000);
	}
}




/***
 * Launch the tasks and scheduler
 */
void vLaunch( void) {

	//Start blink task
    TaskHandle_t task;
    xTaskCreate(mainTask, "MainThread", 500, NULL, TASK_PRIORITY, &task);

    /* Start the tasks and timer running. */
    vTaskStartScheduler();
}

/***
 * Main
 * @return
 */
int main( void )
{
	//Setup serial over USB and give a few seconds to settle before we start
    stdio_init_all();
    sleep_ms(2000);
    printf("GO\n");

    //Start tasks and scheduler
    const char *rtos_name = "FreeRTOS";
    printf("Starting %s on core 0:\n", rtos_name);
    vLaunch();


    return 0;
}
