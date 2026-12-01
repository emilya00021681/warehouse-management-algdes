/*

Algorithm & Design Brief 2026

Below is my compiled code demonstrating my development of my Algorithm and Design CA 2026.

This his project designs and implements a tool to organise, analyse and optimise inbound items from a warehouse. 
There are four teams that read in records. I have been required to do the following:

First, I must design a suitable data structure to store all relevant container information ex. container ID

Secondly, I am to create my own test data. Each teams file must have more than 10 products that have been scanned in. 
The times must be evenly distributed between 8am and 5pm. This data will be used to test each part of the program and must be initially unordered.

Thirdly,  I am to create a test plan for each task which to show how I ensured my implementation meets the design requirements for each of the 4 tasks.

Fourthly, I must produce a flowchart for Task 2 and pseudocode for Tasks 1–4 to outline the logic of each solution.

Each task is described at the beginning of its dedicated section. For each task I will create a separate c file and combine each as I go along. 
I have chosen to do this to ensure that each task works independently before combining all tasks together; 
this will help with the debugging process of my code and help with my own visualization of the project.

A00021681
Emily Bolton
*/

#include <stdio.h>

//symbolic name for records array size
#define MAX_RECORDS 50

// - define struct template for timestamp
struct timestamp
{
    int hours;
    int minutes;
    int seconds;
};

// - define struct template for containers
struct container
{
    int container_id;
    struct timestamp time;
    int weight;
    int productCode;
    int arrivalTemperature;
    int courier_id;
};

// - fxn for test data needs prototype to be defined in header file
void testData(struct container arr[]);
// - Task 2 fxn 1 for mergesort
void mergeSortTime(struct container arr[], int left, int right);
// - Task 2 fxn 2 for mergesort
void mergeTime(struct container arr[], int left, int mid, int right);
// - compare time function as needs to be ordered by timestamp
int compareTime(struct timestamp *ptr1, struct timestamp *ptr2);
// - fxn for lowest stack sort needs prototype to be defined in header file
void lowestStackSort(struct container records[], struct container dispatchList[]);
// - fxn for printing data needs prototype to be defined in header file
void displayDispatchList(struct container dispatchList[], int size);
// - Task 3 fxn 1 for mergesort
void mergeSortProduct(struct container arr[], int left, int right);
// - Task 3 fxn 2 for mergesort
void mergeProduct(struct container arr[], int left, int mid, int right);
// - compare product code as needs to be ordered by product code for binary search
int compareProduct(struct container *ptr1, struct container *ptr2);
// - fxn to find earliest occurence of a product
int binarySearchProduct(struct container records[], int size, int productCode);
// - fxn for user interface to search for certain product
void searchUI(struct container records[], int size);
// - fxn for counting number of products per file [container]
void countProducts(struct container records[], int size);


int main()
{
    //- one struct array initilaise in main
    struct container records[MAX_RECORDS];
    //- initialise struct array for dispatch list initialise in main
    struct container dispatchList[MAX_RECORDS];
    // - initialse array to copy data to for task 3
    struct container searchProduct[MAX_RECORDS];

    // - fxn for test data needs to be called on in main
    testData(records);
    int size = sizeof(records)/sizeof(records[0]); //needed for mergesort

    // - fxn for merge-sort in main
    mergeSortTime(records, 0, 11);
    mergeSortTime(records, 12, 23);
    mergeSortTime(records, 24, 34);
    mergeSortTime(records, 35, 49);

    // - print data after mergesort with for loop [adding something to calculate size of array beforehand]

    printf("----Organised Test Data - Team 1----\n");
    for(int i=0; i<12; i++)
    {
        printf("Container ID: %d\n", records[i].container_id);
        printf("Time: %d:%d:%d\n", records[i].time.hours, records[i].time.minutes, records[i].time.seconds);
        printf("Weight: %d\n", records[i].weight);
        printf("Product Code: %d\n", records[i].productCode);
        printf("Arrival Temp: %d\n", records[i].arrivalTemperature);
        printf("Courier ID: %d\n\n", records[i].courier_id);
    }

    printf("----Organised Test Data - Team 2----\n");
    for(int i=12; i<24; i++)
    {
        printf("Container ID: %d\n", records[i].container_id);
        printf("Time: %d:%d:%d\n", records[i].time.hours, records[i].time.minutes, records[i].time.seconds);
        printf("Weight: %d\n", records[i].weight);
        printf("Product Code: %d\n", records[i].productCode);
        printf("Arrival Temp: %d\n", records[i].arrivalTemperature);
        printf("Courier ID: %d\n\n", records[i].courier_id);
    }

    printf("----Organised Test Data - Team 3----\n");
    for(int i=24; i<35; i++)
    {
        printf("Container ID: %d\n", records[i].container_id);
        printf("Time: %d:%d:%d\n", records[i].time.hours, records[i].time.minutes, records[i].time.seconds);
        printf("Weight: %d\n", records[i].weight);
        printf("Product Code: %d\n", records[i].productCode);
        printf("Arrival Temp: %d\n", records[i].arrivalTemperature);
        printf("Courier ID: %d\n\n", records[i].courier_id);
    }

    printf("----Organised Test Data - Team 4----\n");
    for(int i=35; i<50; i++)
    {
        printf("Container ID: %d\n", records[i].container_id);
        printf("Time: %d:%d:%d\n", records[i].time.hours, records[i].time.minutes, records[i].time.seconds);
        printf("Weight: %d\n", records[i].weight);
        printf("Product Code: %d\n", records[i].productCode);
        printf("Arrival Temp: %d\n", records[i].arrivalTemperature);
        printf("Courier ID: %d\n\n", records[i].courier_id);
    }

    lowestStackSort(records, dispatchList);
    displayDispatchList(dispatchList, MAX_RECORDS);

    // - copy original data for original array into array for binary search
    for(int i = 0; i < size; i++)
    {
        searchProduct[i] = records[i];
    }

    // - fxn to sort copy of array by product code
    mergeSortProduct(searchProduct, 0, size-1);

    searchUI(searchProduct, size); // call on function to initialise user interface for searching for product

    countProducts(records, size);

    return(0);
}

// - fxn for test data needs to be defined after main
void testData(struct container records[])
{
    //file 1 - records for team 1
    records[0] = (struct container){1034, {13, 10, 55}, 220, 534, -3, 2};
    records[1] = (struct container){1002, {8, 5, 20}, 200, 502, 3, 2};
    records[2] = (struct container){1048, {15, 45, 30}, 285, 548, 1, 4};
    records[3] = (struct container){1015, {10, 0, 45}, 290, 515, 4, 3};
    records[4] = (struct container){1027, {12, 0, 45}, 420, 527, 6, 3};
    records[5] = (struct container){1007, {8, 40, 25}, 90, 507, 2, 3};
    records[6] = (struct container){1042, {14, 30, 15}, 260, 542, 1, 2};
    records[7] = (struct container){1010, {9, 10, 55}, 320, 510, 0, 2};
    records[8] = (struct container){1038, {13, 50, 35}, 405, 538, 6, 2};
    records[9] = (struct container){1001, {8, 0, 10}, 120, 501, 5, 1};
    records[10] = (struct container){1045, {15, 0, 45}, 280, 545, 4, 1};
    records[11] = (struct container){1023, {11, 20, 5}, 205, 523, 3, 3};
    
    //file 2 - records for team 2
    records[12] = (struct container){1018, {10, 30, 15}, 410, 518, 7, 2};
    records[13] = (struct container){1031, {12, 40, 25}, 150, 531, 2, 3};
    records[14] = (struct container){1005, {8, 20, 50}, 180, 505, 4, 1};
    records[15] = (struct container){1049, {16, 10, 40}, 305, 549, 0, 1};
    records[16] = (struct container){1020, {10, 50, 35}, 275, 520, 2, 4};
    records[17] = (struct container){1036, {13, 30, 15}, 185, 536, 3, 4};
    records[18] = (struct container){1009, {9, 0, 45}, 275, 509, 1, 1};
    records[19] = (struct container){1040, {14, 10, 55}, 360, 540, 2, 4};
    records[20] = (struct container){1012, {9, 30, 15}, 260, 512, 3, 4};
    records[21] = (struct container){1025, {11, 40, 25}, 315, 525, -1, 1};
    records[22] = (struct container){1030, {12, 30, 15}, 260, 530, 4, 2};
    records[23] = (struct container){1003, {8, 10, 30}, 150, 503, -2, 3};
    
    //file 3 - records for team 3
    records[24] = (struct container){1046, {15, 15, 10}, 245, 546, 3, 2};
    records[25] = (struct container){1017, {10, 20, 5}, 330, 517, 5, 1};
    records[26] = (struct container){1029, {12, 20, 5}, 180, 529, 3, 1};
    records[27] = (struct container){1039, {14, 0, 45}, 230, 539, 4, 3};
    records[28] = (struct container){1013, {9, 40, 25}, 310, 513, 6, 1};
    records[29] = (struct container){1041, {14, 20, 5}, 175, 541, 3, 1};
    records[30] = (struct container){1006, {8, 30, 15}, 220, 506, 6, 2};
    records[31] = (struct container){1033, {13, 0, 45}, 340, 533, 0, 1};
    records[32] = (struct container){1021, {11, 0, 45}, 360, 521, 1, 1};
    records[33] = (struct container){1044, {14, 50, 35}, 210, 544, 2, 4};
    records[34] = (struct container){1004, {8, 15, 40}, 300, 504, 7, 4};

    //file 4 - records for team 4
    records[35] = (struct container){1016, {10, 10, 55}, 210, 516, 3, 4};
    records[36] = (struct container){1035, {13, 20, 5}, 310, 535, 2, 3};
    records[37] = (struct container){1026, {11, 50, 35}, 195, 526, 2, 2};
    records[38] = (struct container){1047, {15, 30, 20}, 265, 547, 2, 3};
    records[39] = (struct container){1014, {9, 50, 35}, 175, 514, 2, 2};
    records[40] = (struct container){1032, {12, 50, 35}, 275, 532, 1, 4};
    records[41] = (struct container){1019, {10, 40, 25}, 190, 519, 6, 3};
    records[42] = (struct container){1043, {14, 40, 25}, 300, 543, 0, 3};
    records[43] = (struct container){1028, {12, 10, 55}, 305, 528, 5, 4};
    records[44] = (struct container){1008, {8, 50, 35}, 400, 508, 8, 4};
    records[45] = (struct container){1022, {11, 10, 55}, 125, 522, 4, 2};
    records[46] = (struct container){1037, {13, 40, 25}, 295, 537, 5, 1};
    records[47] = (struct container){1011, {9, 20, 5}, 140, 511, -5, 3};
    records[48] = (struct container){1049, {16, 10, 40}, 305, 549, 0, 1};
    records[49] = (struct container){1050, {16, 30, 50}, 325, 550, -2, 2};
}

// - PART 1 of standard mergesort fxn but will pass struct array, initial index and final index as parameters and divide array
void mergeSortTime(struct container arr[], int left, int right)
{
    int mid; //initalising variable to assign middle index value to

    if (left<right) //if left index is less than the  right index
    {
        mid = left + (right-left)/2; //Eg. middle index is equal to 0+(3-0)/2: therefore middle index is equal to 1

        mergeSortTime(arr, left, mid); // passes array as argument with eg. 0(left index) as left index and 1(mid index) as right index and repeats
        mergeSortTime(arr, mid+1, right); //passes array as argument with eg. 2(mid+1) as left index and 3(right index) as right index

        //call on fxn 2 of merge sort called merge to compare and combine
        mergeTime(arr, left, mid, right); //pasing array, initial index, middle index and right index as arguments
    }
}

// - PART 2 of standard mergesort fxn to compare and combine with additional function defined below to specifically compare timestamps
void mergeTime(struct container arr[], int left, int mid, int right)
{
    int a, b, c; //initialsing variables used to represent index used later on

    //work out the size of each half of array [left->middle & middle->right]
    int sizeSide1 = mid-left+1;
    int sizeSide2 = right-mid;

    //initilaise struct arrays to use to copy data
    struct container leftArr[sizeSide1], rightArr[sizeSide2];

    //protect data by copying to temprary arrays
    for(a=0; a<sizeSide1; a++) //a is set to 0, while a is less than the size of the left half carry out the following then add 1
    {
        leftArr[a] = arr[left+a];
    }
    for(b=0; b<sizeSide2; b++) //we are repeating the same steps for the right half
    {
        rightArr[b] = arr[mid+1+b];
    }

    //set each index
    a = 0; //left array
    b = 0; //right array
    c = left; //main array

    //while both sides have elements to compare
    while(a<sizeSide1 && b<sizeSide2)
    {
        //implement compareTime function
        if(compareTime(&leftArr[a].time, &rightArr[b].time)<=0) //if (left side is lower value than rught)/(both sides are equal)
        {
            arr[c] = leftArr[a];
            a++;
        }
        else //if right side less than left
        {
            arr[c] = rightArr[b];
            b++;
        }
        c++;

    }

    //copy leftover values as while loop ends when one side runs out of values to compare
    while(a<sizeSide1) //left side leftovers
    {
        arr[c] = leftArr[a];
        a++;
        c++;
    }
    while(b<sizeSide2) //right side leftovers
    {
        arr[c] = rightArr[b];
        b++;
        c++;
    }
}


//this function compares hours then minutes [if needed], then seconds [if needed]
//returning a -1 means the left side is a lower value than the right
//returning a 1 means the right side is a lower value than the left
//returning a 0 means both sides are perfectly equal
int compareTime(struct timestamp *ptr1, struct timestamp *ptr2)
{
    if(ptr1->hours < ptr2->hours)
    {
        return -1;
    }
    else if(ptr1->hours > ptr2->hours)
    {
        return 1;
    }
    else if(ptr1->minutes < ptr2->minutes)
    {
        return -1;
    }
    else if(ptr1->minutes > ptr2->minutes)
    {
        return 1;
    }
    else if(ptr1->seconds < ptr2->seconds)
    {
        return -1;
    }
    else if(ptr1->seconds > ptr2->seconds)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

// - fxn for lowest stack sort to combine the 4 already sorted files into one dispatch list
void lowestStackSort(struct container records[], struct container dispatchList[])
{
    //initialise variables to represent the starting index of each file
    int start1 = 0, start2 = 12, start3 = 24, start4 = 35;

    //initialise variables to represent the final index of each file
    int end1 = 11, end2 = 23, end3 = 34, end4 = 49;

    int count = 0; //initialising variable used to represent index of dispatch list
    int lowestIndex; //initialising variable used to store the index of the lowest time value

    //while at least one file still has records left to compare
    while(start1<=end1 || start2<=end2 || start3<=end3 || start4<=end4)
    {
        lowestIndex = -1; //assign -1 to indicate that no lowest value has been chosen yet

        //if file 1 still has a record remaining assign its current index as the first possible lowest value
        if(start1<=end1)
            lowestIndex = start1;

        //if file 2 still has a record remaining compare it to the current lowest value
        if(start2<=end2)
        {
            //if no lowest value has been assigned yet OR file 2 has an earlier time value
            if(lowestIndex == -1 || compareTime(&records[start2].time, &records[lowestIndex].time)<0)
                lowestIndex = start2; //assign file 2 index as the new lowest value
        }

        //repeat the same steps for file 3
        if(start3<=end3)
        {
            //if file 3 has an earlier time than the current lowest value assign it as the new lowest
            if(lowestIndex == -1 || compareTime(&records[start3].time, &records[lowestIndex].time)<0)
                lowestIndex = start3;
        }

        //repeat the same steps for file 4
        if(start4<=end4)
        {
            //if file 4 has an earlier time than the current lowest value assign it as the new lowest
            if(lowestIndex == -1 || compareTime(&records[start4].time, &records[lowestIndex].time)<0)
                lowestIndex = start4;
        }

        //copy the lowest time value record into the dispatch list
        dispatchList[count]=records[lowestIndex];
        count++; //move to the next index of the dispatch list

        //increase the index of the file the lowest value came from
        if (lowestIndex == start1)
            start1++;
        else if (lowestIndex == start2)
            start2++;
        else if (lowestIndex == start3)
            start3++;
        else if (lowestIndex == start4)
            start4++;
    }
}

void displayDispatchList(struct container dispatchList[], int size)
{
    printf("----Today's Dispatch List----\n");

    for (int i = 0; i<size; i++)
    {
        printf("\nContainer ID: %d\n", dispatchList[i].container_id);
        printf("Time: %d:%d:%d\n", dispatchList[i].time.hours, dispatchList[i].time.minutes, dispatchList[i].time.seconds);
        printf("Weight: %d\n", dispatchList[i].weight);
        printf("Product Code: %d\n", dispatchList[i].productCode);
        printf("Temp: %d\n", dispatchList[i].arrivalTemperature);
        printf("Courier ID: %d\n", dispatchList[i].courier_id);
    }
}

// - PART 1 of merge sort for task 3 to divide array by product code
void mergeSortProduct(struct container arr[], int left, int right)
{
    int mid;

    if(left < right)
    {
        mid = left + (right-left)/2;

        mergeSortProduct(arr, left, mid);
        mergeSortProduct(arr, mid+1, right);

        mergeProduct(arr, left, mid, right);
    }
}

// - PART 2 of merge sort for task 3 to compare and combine by product code
void mergeProduct(struct container arr[], int left, int mid, int right)
{
    int a, b, c;

    int sizeSide1 = mid-left+1;
    int sizeSide2 = right-mid;

    struct container leftArr[sizeSide1], rightArr[sizeSide2];

    for(a=0; a<sizeSide1; a++)
    {
        leftArr[a] = arr[left+a];
    }

    for(b=0; b<sizeSide2; b++)
    {
        rightArr[b] = arr[mid+1+b];
    }

    a = 0;
    b = 0;
    c = left;

    while(a<sizeSide1 && b<sizeSide2)
    {
        if(compareProduct(&leftArr[a], &rightArr[b]) <= 0)
        {
            arr[c] = leftArr[a];
            a++;
        }
        else
        {
            arr[c] = rightArr[b];
            b++;
        }
        c++;
    }

    while(a<sizeSide1)
    {
        arr[c] = leftArr[a];
        a++;
        c++;
    }

    while(b<sizeSide2)
    {
        arr[c] = rightArr[b];
        b++;
        c++;
    }
}

//this function compares records by product code
//if product codes are equal it then compares time so earliest occurrence comes first
int compareProduct(struct container *ptr1, struct container *ptr2)
{
    if(ptr1->productCode < ptr2->productCode)
    {
        return -1;
    }
    else if(ptr1->productCode > ptr2->productCode)
    {
        return 1;
    }
    else
    {
        return compareTime(&ptr1->time, &ptr2->time);
    }
}

// - fxn for task 3 to search for earliest occurrence of a product using binary search
int binarySearchProduct(struct container records[], int size, int productCode)
{
    int low = 0; //initialising variable to represent starting index of array
    int high = size - 1; //initialising variable to represent final index of array
    int mid; //initialising variable to assign middle index value to
    int result = -1; //initialising variable to assign index of product found to [default is -1 meaning not found]

    //while starting index is less than or equal to final index
    while(low <= high)
    {
        //assign middle index value using formula
        mid = low + (high-low)/2;

        //if product code at middle index is equal to product code being searched
        if(records[mid].productCode == productCode)
        {
            result = mid; //assign mid to result as product has been found

            //move to left side of array to find earliest occurrence of product
            high = mid - 1;
        }
        //if product code at middle index is less than product code being searched
        else if(records[mid].productCode < productCode)
        {
            low = mid + 1; //ignore left half and move to right half
        }
        else //if product code at middle index is greater than product code being searched
        {
            high = mid - 1; //ignore right half and move to left half
        }
    }

    //return result (index of earliest occurrence or -1 if not found)
    return result;
}

// - fxn for task 3 to provide user interface to search for earliest occurrence of a product
void searchUI(struct container records[], int size)
{
    int productCode; //initialising variable to assign user input for product code to
    int result; //initialising variable to assign index returned from binary search to

    //prompt for user to enter product code
    printf("\n----Product Search----\n");
    printf("Please enter a product code: ");
    scanf("%d", &productCode); //reading in standard inout

    //call on binarySearchProduct() passing struct array, size of array and product code as arguments
    result = binarySearchProduct(records, size, productCode);

    //if result is equal to -1 product was not found in array
    if(result == -1)
    {
        printf("\nThat product code could not be found.\n");
    }
    else //if product is found in array
    {
        //print earliest occurrence of that product to standard output
        printf("\n----Earliest Occurrence Found----\n");

        //print structure information at index result of array records
        printf("Container ID: %d\n", records[result].container_id);
        printf("Time: %02d:%02d:%02d\n",
               records[result].time.hours,
               records[result].time.minutes,
               records[result].time.seconds);
        printf("Weight: %d\n", records[result].weight);
        printf("Product Code: %d\n", records[result].productCode);
        printf("Arrival Temp: %d\n", records[result].arrivalTemperature);
        printf("Courier ID: %d\n", records[result].courier_id);
    }
}

// - fxn for task 4 to count number of unique product codes in each file
void countProducts(struct container records[], int size)
{
    int i, j; //initialising variables used to represent index of outer and inner loops
    int unique; //initialising variable used to determine if current product code is unique

    //initialising counters for each file to store number of unique products
    int count1 = 0, count2 = 0, count3 = 0, count4 = 0;

    //FILE 1 (index 0–11)
    //for each record in file 1 check if product code has appeared before
    for(i = 0; i <= 11; i++) //i starts at 0 and continues while i is less than or equal to 11
    {
        unique = 1; //assume product code is unique before checking

        //compare current product code with all previous product codes in file 1
        for(j = 0; j < i; j++) //j starts at 0 and continues while j is less than i
        {
            //if product code at current index is equal to product code at previous index
            if(records[i].productCode == records[j].productCode)
            {
                unique = 0; //set unique to 0 as product code has already appeared
                break; //exit inner loop early as no further checking is needed
            }
        }

        //if product code is still unique after checking previous values
        if(unique == 1)
        {
            count1++; //increase count of unique products for file 1
        }
    }

    //FILE 2 (index 12–23)
    //repeat same process for file 2
    for(i = 12; i <= 23; i++) //loop through file 2 section of array
    {
        unique = 1; //assume product code is unique

        //compare with previous records within file 2 only
        for(j = 12; j < i; j++)
        {
            if(records[i].productCode == records[j].productCode)
            {
                unique = 0; //product code already exists in this file
                break;
            }
        }

        if(unique == 1)
        {
            count2++; //increase count for file 2
        }
    }

    //FILE 3 (index 24–34)
    //repeat same process for file 3
    for(i = 24; i <= 34; i++) //loop through file 3 section
    {
        unique = 1;

        //compare with previous records within file 3
        for(j = 24; j < i; j++)
        {
            if(records[i].productCode == records[j].productCode)
            {
                unique = 0;
                break;
            }
        }

        if(unique == 1)
        {
            count3++; //increase count for file 3
        }
    }

    //FILE 4 (index 35–49)
    //repeat same process for file 4
    for(i = 35; i <= 49; i++) //loop through file 4 section
    {
        unique = 1;

        //compare with previous records within file 4
        for(j = 35; j < i; j++)
        {
            if(records[i].productCode == records[j].productCode)
            {
                unique = 0;
                break;
            }
        }

        if(unique == 1)
        {
            count4++; //increase count for file 4
        }
    }

    //print final report to standard output
    printf("\n----Unique Products Per File----\n");

    //print number of unique products in each file
    printf("File 1: %d unique products\n", count1);
    printf("File 2: %d unique products\n", count2);
    printf("File 3: %d unique products\n", count3);
    printf("File 4: %d unique products\n", count4);
}