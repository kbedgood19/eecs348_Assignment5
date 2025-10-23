//Kaitlyn Bedgood
//KU ID: 3190399
//Assignment5.c
//10/22/2025
//Sources: ChatGPT, W3school

#include <stdio.h> //input and output functions
#include <stdlib.h> //numeric conversion functions
#include <string.h> //string handling
#include <time.h> //date time handling

//constants
#define MAX_HEAP_SIZE 100
#define MAX_STRING 100 

//struct used to store emails
//syntax came from W3school
struct Email {
    char sender[MAX_STRING];
    char subject[MAX_STRING];
    char date[MAX_STRING];
};

struct Email heap[MAX_HEAP_SIZE];
int heap_size =0;

int priority(char sender[]){
    if (strcmp(sender, "Boss")==0){
        return 5;
    }
    else if (strcmp(sender, "Subordinate")==0){
        return 4;
    }
    else if (strcmp(sender, "Peer")==0){
        return 3;
    }
    else if (strcmp(sender, "ImportantPErson")==0){
        return 2;
    }
    else if (strcmp(sender, "OtherPerson")==0){
        return 1;
    }
    else{
        return 0;
    }
}

//get_date_value was written with help from ChatGPT
//get_date_value converts the date string into time_t value for comparison
//need the newer email to take priority
//format of date is mm-dd-yyyy
time_t get_date_value(char date[]) { //time_t comes from <time.h> stores calender time as a number
    int month, day, year; //will hold broken down values
    struct tm t; //defined in <time.h> that holds broken down time values

    if (sscanf(date, "%d-%d-%d", &month, &day, &year) != 3) {//sscanf reads text from string using a pattern
    //"%d-%d-%d" expects an integer then "-" integer "-" integer
        return 0; //return 0 if the format is wrong 
    }

    //struct fields below
    t.tm_year = year - 1900; //years since 1900
    t.tm_mon = month - 1; //January= 0 so months is 0-11
    t.tm_mday = day; 
    t.tm_hour = 0; //hour, min, and sec is not used so they are set to 0
    t.tm_min = 0;
    t.tm_sec = 0;
    t.tm_isdst = -1; //checks for daylight savings time

    return mktime(&t); //takes pointer to a struct tm and converts it to single time_t value
}


//I used the idea of return 1 and -1 from chatGPT to compare the emails
/*
Compares emails to decide which is higher priority
first deciding factor is the sender's importance, if both emails come from the same
sender then the newest email is the most important.

the function takes two parameters, two Email structs to compare

returns 1 if the first email is higher priority 
returns -1 if the second email is higher priority
*/

int compare_emails(struct Email first, struct Email second){
    int a = priority(first.sender); //a is the first email sender
    int b = priority(second.sender); //b is the second email sender

    if (a > b){ //compares the first and second sender
        return 1; //if first sender is greater return 1
    }
    if (b > a){ //compares the first and second sender
        return -1; //if second sender is greater return -1
    }

    //convert first and second dates to time_t values for comparison
    time_t dateA = get_date_value(first.date);
    time_t dateB = get_date_value(second.date);

    if (dateA > dateB){ //compares first and second date
        return 1; //if first date is larger return 1
    } 
    if (dateA < dateB){ //compares first and second date
        return -1;} //if second date is larger return -1


    return 0;

}

//swaps the emails in the heap
void swap (int i, int j){

    struct Email temp = heap[i]; //temp email for placeholder, email at i is in temp
    heap[i] = heap[j]; //email at j goes into i
    heap[j] = temp; //move i to j
}

//moves email up the heap, uses the index as a parameter
//swap() is used within upheap function
void upheap(int index){
    if (index ==0){ //if index is 0, we are at the root of the heap, no need to upheap
        return;
    }
    int parent = (index -1)/2; //formula to find parent of the index
    //use compare_emails to compare the current email and the parent
    if (compare_emails(heap[index], heap[parent]) >0){ 
        //if the return from compare_emails is greater than 0, swap the parent and child
        swap(index, parent);
        upheap(parent); //recursive call to keep upheaping
    }

    //if parent is larger than child, upheap is complete
}

void downheap(int index){
    int left = 2 * index +1;
    int right = 2 * index +2;
    int largest = index;

    if (left < heap_size && compare_emails(heap[left], heap[right]) > 0){
        largest = left;
    }
    if (right < heap_size && compare_emails(heap[right], heap[largest])> 0){
        largest = right;
    }

    if (largest != index){
        swap(index, largest);
        downheap(largest);
    }
}

void add_email(struct Email new){
    if (heap_size >= MAX_HEAP_SIZE){
        printf("Heap is full");
        return;
    }
    heap[heap_size] = new;
    upheap(heap_size);
    heap_size++;
}

void remove_root(){
    if (heap ==0){
        printf("There are no emails.\n");
        return;
    }
    heap[0] = heap[heap_size-1];
    heap_size--;
    downheap(0);
}
void peek(){
    if (heap_size == 0){
        printf("There are no emails.\n");
        return;
    }

    printf("Next email:\n");
    printf("\tSender: %s\n", heap[0].sender);
    printf("\tSubject: %s\n", heap[0].subject);
    printf("\tDate: %s\n\n", heap[0].date);
}
void count_emails(){
    if (heap_size == 0){
        printf("There are no emails.\n");
    }
    else if (heap_size == 1){
        printf("There is 1 email.\n");
    }
    else{
        printf("There are %d emails.\n", heap_size);
    }
}
void read_file(char filename[]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Could not open file.\n");
        return;
    }

    char line[200];
    while (fgets(line, sizeof(line), file)) {
        /* remove newline if it exists */
        line[strcspn(line, "\n")] = 0;

        if (strncmp(line, "EMAIL", 5) == 0) {
            struct Email e;
            /* format: EMAIL Sender,Subject,Date */
            sscanf(line, "EMAIL %[^,],%[^,],%s", e.sender, e.subject, e.date);
            add_email(e);
        } else if (strncmp(line, "COUNT", 5) == 0) {
            count_emails();
        } else if (strncmp(line, "NEXT", 4) == 0) {
            peek();
        } else if (strncmp(line, "READ", 4) == 0) {
            remove_root();
        }
    }

    fclose(file);
}
int main(){
    read_file("Assignment5_Test_File.txt");
    return 0;
}