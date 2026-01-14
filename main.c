

// << Given a  name of the stations file and the bike trips file, give a quick statistic, a summery of bike duration, all station, nearby stations, starting time histogram, and existing station under specific command (more detail below)>>
//
// << Rocelyn Young>>
// << Northwestern University >>
// << CS211 >>
// << Spring 2025 >>

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h> 

#include "dist.h"

// Store all collected Divvy Stations, with total number of stations and the container capacity
struct Divvy_ALL_Stations {
    struct Divvy_Station* Divvy_Station;
    int Total_Station;
    int Capacity;
};

// Store each Divvy Station with it's characteristic
struct Divvy_Station {
    char* Station_ID;
    int Capacity;
    double Latitude;
    double Longtitude;
    char* Name;
};

// Store all collected Divvy Bike Trip, with total number of trips and the container capacity

struct Divvy_ALL_Bike_Trips {
    struct Divvy_Bike_Trip* Divvy_Bike_Trip;
    int Total_Trips;
    int Capacity;
};
// Store each Divvy Bike Trip with it's characteristic
struct Divvy_Bike_Trip {
    char* Trip_ID;
    char* Bike_ID;
    char* Start_Station_ID;
    char* End_Station_ID;
    int Trip_Duration;
    char* Start_Time;
};

//
// Access total for bike trip and stations, calculate bike capacity, and print these
//

static void Stats_Helper(struct Divvy_ALL_Bike_Trips* Divvy_ALL_Bike_Trips, struct Divvy_ALL_Stations* Divvy_ALL_Stations){
    printf("  stations: %d\n",Divvy_ALL_Stations->Total_Station);
    printf("  trips: %d\n",Divvy_ALL_Bike_Trips->Total_Trips);

    int bike_capacity_counter = 0;
    for (int i = 0; i < Divvy_ALL_Stations->Total_Station; i++ ) {
        bike_capacity_counter = bike_capacity_counter + Divvy_ALL_Stations->Divvy_Station[i].Capacity;
    }

    printf("  total bike capacity: %d\n\n",bike_capacity_counter);
}


//
// Analyzes Bike Trip starting time (in seconds) and places into one of the 5 categories based on durations.
// 
static void Durations_Helper(struct Divvy_ALL_Bike_Trips* Divvy_ALL_Bike_Trips){
    int below_30_min_counter = 0;
    int between_30_min_N_60_min_counter = 0;
    int between_1hrs_N_2hrs_counter = 0;
    int between_2hrs_N_5hrs_counter = 0;
    int above_5hrs_counter = 0;

    for (int i = 0; i < Divvy_ALL_Bike_Trips->Total_Trips; i++ ) {
        int duration = Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[i].Trip_Duration;
        if (duration <= 1800) {
            below_30_min_counter = below_30_min_counter + 1;}

        else if (duration > 1800 && duration <= (60*60)) {
            between_30_min_N_60_min_counter = between_30_min_N_60_min_counter + 1;}

        else if (duration > (60*60) && duration <= (2*60*60)) {
            between_1hrs_N_2hrs_counter = between_1hrs_N_2hrs_counter + 1;}

        else if (duration > (2*60*60) && duration <= (5*60*60)) {
            between_2hrs_N_5hrs_counter = between_2hrs_N_5hrs_counter + 1;}

        else if (duration > (5*60*60)) {
            above_5hrs_counter = above_5hrs_counter + 1;}}

    printf("  trips <= 30 mins: %d\n",below_30_min_counter);
    printf("  trips 30..60 mins: %d\n",between_30_min_N_60_min_counter);
    printf("  trips 1-2 hrs: %d\n",between_1hrs_N_2hrs_counter);
    printf("  trips 2-5 hrs: %d\n",between_2hrs_N_5hrs_counter);
    printf("  trips > 5 hrs: %d\n\n",above_5hrs_counter);
}

//
// Analyse the hour of start ride time. Add it up per each hour increment
//

struct Histogram_Start_Time {
    int hour;
    int count;
};

static void Starting_Helper(struct Divvy_ALL_Bike_Trips* Divvy_ALL_Bike_Trips) {
    struct Histogram_Start_Time* Histogram_Start_Time = (struct Histogram_Start_Time*) malloc(24 * sizeof(struct Histogram_Start_Time));
    // Initiliaze hours and counts
    for (int i = 0; i < 24; i++) {
        Histogram_Start_Time[i].hour = i;
        Histogram_Start_Time[i].count = 0;
    }
    // Go through all start time and count accordingly
    for (int i = 0; i < Divvy_ALL_Bike_Trips->Total_Trips; i++) {
        char* start_hour = Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[i].Start_Time;
        // Access the hour only
        char* hour_only = strtok(start_hour, ":"); // DOUBLE CHECK LATER IF USED RIGHT
        int hour_only_int = atoi(hour_only);
        Histogram_Start_Time[hour_only_int].count = Histogram_Start_Time[hour_only_int].count + 1;} // Access the Add into it

    // Go through historgram and print out hours and the counts    
    for (int i = 0; i < 24; i++) {
        printf("  %d: %d\n", Histogram_Start_Time[i].hour, Histogram_Start_Time[i].count);
    }
    printf("\n");
    free(Histogram_Start_Time);    
}

//
// Given a latiude, longtitude, and miles scope, return the stations nearby from nearest to farthest. If non found, print 'none found'
//
struct Distance_N_Station_Name { // Help with keeping everything when sorting
    double Distance;
    char* Station_Name;
    char* Station_ID;

};

// Take in struct Distance_N_Station_Name and sort it based on its Distance member. Use for qsort in Nearme_Helper.
static int compare_function(const void* x, const void* y) { // sorting function
            struct Distance_N_Station_Name* A = ((struct Distance_N_Station_Name*) x);
            struct Distance_N_Station_Name* B = ((struct Distance_N_Station_Name*) y); 

            if (A->Distance < B->Distance) {
                return -1;}
            else if (A->Distance > B->Distance){
                return 1;}
            else {
                return 0;}
}
// Go through Divvy Station to calcute it's distance based on the given lat, lon. If it meet the scope distance, include it in Distance_N_Station_Name. Sort it and print 
static void Nearme_Helper(struct Divvy_ALL_Stations* Divvy_ALL_Stations) {
    // Get lat, lon, and scope input
    double lat, lon, scope;
    int read = scanf("%lf %lf %lf", &lat, &lon, &scope);
    if (read != 3) {
        printf("FAILED");}

    bool station_found = false;
    struct Distance_N_Station_Name* nearby_stations = (struct Distance_N_Station_Name*) malloc( Divvy_ALL_Stations->Total_Station * sizeof(struct Distance_N_Station_Name));
    int nearby_stations_index = 0;

    // Go through each station to find distance. If matches scope, then add to Distance_N_Station_Name
    for (int i = 0; i < Divvy_ALL_Stations->Total_Station;i++ ) {
        double distance = distBetween2Points(Divvy_ALL_Stations->Divvy_Station[i].Latitude, Divvy_ALL_Stations->Divvy_Station[i].Longtitude, lat, lon);
        // printf("%f\n", distance);
    
        if (distance <= scope) {
            nearby_stations[nearby_stations_index].Distance = distance;
            nearby_stations[nearby_stations_index].Station_Name =  Divvy_ALL_Stations->Divvy_Station[i].Name;
            nearby_stations[nearby_stations_index].Station_ID = Divvy_ALL_Stations->Divvy_Station[i].Station_ID;
            station_found = true;
            nearby_stations_index++;}}

    printf("  The following stations are within %g miles of (%g, %g):\n",scope,lat,lon);
    if (station_found == false) { // None if found
        printf("  none found\n\n");}

    else {
        // Sort values from nearest to farthes
        qsort(nearby_stations, nearby_stations_index, sizeof(struct Distance_N_Station_Name), compare_function);

        // Print the station and the distance
        for (int i = 0; i < nearby_stations_index; i++) {

            printf("  station %s (%s): %.6g miles\n", nearby_stations[i].Station_ID,nearby_stations[i].Station_Name, nearby_stations[i].Distance);
            // Not freeing inner of nearby_stations_index due to being a shallow copy of Divvy_ALL_Stations. Handles during freeing of Divvy_ALL_Stations
            }
        printf("\n");
    }
    free(nearby_stations);   // free outer container   
}

//
// Sort all station in alphabetical order by name. Include name, Station Id, position (lat, lot), capacity, and total number of bike trip where this station is the start or ending station (if start==end, then count as 1 trip). Used for Print_Stations_Helper and Find_Stations_Helper
//

struct Stations_Info { // Help with sorting it out
    char* Station_Name;
    char* Station_ID;
    double Latitude;
    double Longtitude;
    int Capacity;
    int Total_Bikes;
};
// Take in struct Stations_Info and sort it based on its station name. Use for qsort in All_Stations_Helper.
static int stations_compare_function(const void* x, const void* y) { // sorting function
            struct Stations_Info* A = ((struct Stations_Info*) x);
            struct Stations_Info* B = ((struct Stations_Info*) y); 

            return strcmp(A->Station_Name,B->Station_Name);
}

static struct Stations_Info* All_Stations_Helper(struct Divvy_ALL_Stations* Divvy_ALL_Stations, struct Divvy_ALL_Bike_Trips* Divvy_ALL_Bike_Trips) {
    struct Stations_Info* Stations_Info = (struct Stations_Info*) malloc( Divvy_ALL_Stations->Total_Station * sizeof(struct Stations_Info));

    for (int i = 0; i < Divvy_ALL_Stations->Total_Station; i++) {
        Stations_Info[i].Total_Bikes = 0; // Intiliazed 0 for total bikes in each station
    }

    // Go through each Station
    for (int i = 0; i < Divvy_ALL_Stations->Total_Station; i++) {
        Stations_Info[i].Station_Name = Divvy_ALL_Stations->Divvy_Station[i].Name;
        Stations_Info[i].Station_ID = Divvy_ALL_Stations->Divvy_Station[i].Station_ID;
        Stations_Info[i].Latitude = Divvy_ALL_Stations->Divvy_Station[i].Latitude;
        Stations_Info[i].Longtitude = Divvy_ALL_Stations->Divvy_Station[i].Longtitude;
        Stations_Info[i].Capacity = Divvy_ALL_Stations->Divvy_Station[i].Capacity;

        // Go through each Bike Trip to count the start/end station trip
        for (int trip_num = 0; trip_num < Divvy_ALL_Bike_Trips->Total_Trips; trip_num++) {
            char* Trip_End_Station  = Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[trip_num].End_Station_ID;
            char* Trip_Start_Station = Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[trip_num].Start_Station_ID;
            char* Current_Station =  Divvy_ALL_Stations->Divvy_Station[i].Station_ID;

            // Check whether the station matches the trip start/end station
            int Start_Check = strcmp(Current_Station,Trip_Start_Station);
            int End_Check = strcmp(Current_Station,Trip_End_Station);

            // Check if the Trip end and start station is the same
            bool same = false;
            int Same_Check = strcmp(Trip_End_Station,Trip_Start_Station); 
            if (Same_Check == 0) {
                same = true;
            }

            // Add count to total bikes if the station is the same
            // Account for if End_Station == Start_Station, then only count it one
            if (Start_Check == 0 && same == false) { 
                Stations_Info[i].Total_Bikes = Stations_Info[i].Total_Bikes + 1;
            }
            if (End_Check == 0 && same == false) {
                Stations_Info[i].Total_Bikes = Stations_Info[i].Total_Bikes + 1;
            }
            if ((End_Check == 0 || Start_Check == 0) && same == true) { 
                Stations_Info[i].Total_Bikes = Stations_Info[i].Total_Bikes + 1;
            }}
    }
    // Sort Station
    qsort(Stations_Info, Divvy_ALL_Stations->Total_Station, sizeof(struct Stations_Info), stations_compare_function);
    return Stations_Info;
}

//
// Print all station in alphabetical order by name. Include name, Station Id, position (lat, lot), capacity, and total number of bike trip
//
static void Print_Stations_Helper(struct Divvy_ALL_Stations* Divvy_ALL_Stations, struct Divvy_ALL_Bike_Trips* Divvy_ALL_Bike_Trips) {
    // Return the ordered Station
    struct Stations_Info* Stations_Info = All_Stations_Helper(Divvy_ALL_Stations,Divvy_ALL_Bike_Trips);

    // Print each station
    for (int i = 0; i < Divvy_ALL_Stations->Total_Station;i++) {
        printf("%s (%s) @ (%.6g, %.6g), %d capacity, %d trips\n",Stations_Info[i].Station_Name, Stations_Info[i].Station_ID,Stations_Info[i].Latitude,Stations_Info[i].Longtitude,Stations_Info[i].Capacity,Stations_Info[i].Total_Bikes);
        // Not freeing inner of nearby_stations_index due to being a shallow copy of Divvy_ALL_Stations. Handles during freeing of Divvy_ALL_Stations
    }
    printf("\n");
    free(Stations_Info);  // Free Container
}


//
// Performs a case-sensitive search of the station (given by the user). Assume innput  is only one word. Print stations with matching substring. Else, print none found
//

static void Find_Stations_Helper(struct Divvy_ALL_Stations* Divvy_ALL_Stations, struct Divvy_ALL_Bike_Trips* Divvy_ALL_Bike_Trips) {
    // Return the ordered Station
    struct Stations_Info* Stations_Info = All_Stations_Helper(Divvy_ALL_Stations,Divvy_ALL_Bike_Trips);

    char* input = (char*) malloc (256 * sizeof(char));  // Use dynamic array as required

    scanf("%s", input); // Take in input
    bool found_bool = false;
    
    // Go through each Station, print if substring is found
    for (int i = 0; i < Divvy_ALL_Stations->Total_Station; i++) {
        char* found = strstr(Stations_Info[i].Station_Name, input); 
        if (found != NULL) { // If found, then good to print
            printf("%s (%s) @ (%.6g, %.6g), %d capacity, %d trips\n",Stations_Info[i].Station_Name, Stations_Info[i].Station_ID,Stations_Info[i].Latitude,Stations_Info[i].Longtitude,Stations_Info[i].Capacity,Stations_Info[i].Total_Bikes);
            found_bool = true; // If found even atleast one, true
            }
            // Not freeing inner of Stations_Info due to being a shallow copy of Divvy_ALL_Stations. Handles during freeing of Divvy_ALL_Stations
        }
    if ( found_bool == false) { // If none if found, print none found
        printf("  none found\n");}
        
    printf("\n");

    free(input); // free allocation input
    free(Stations_Info);  // Free container
}



//
// Access Divvy Station file and put content into Divvy_All_Stations Struct
//


// Handle the act of assigning value to the indiviual structs of Divvy_ALL_Bike_Trips (outer and inner)
static void Assigning_Value_Divvy_All_Stations(struct Divvy_ALL_Stations* Divvy_ALL_Stations, char* file_value, int* file_tracker, int*index_tracker) {
    
    // Help with detemring what struct we are in during value assignment. Declared within function scope to avoid global variable
    enum Station_Text_Type {
    Station_ID,
    Capacity,
    Latitude,
    Longtide,
    Name};

    int length = strlen(file_value) + 1; // Plus 1 for null terminator

    // If running out of space, double capcity and reallocate
    if (*index_tracker == Divvy_ALL_Stations->Capacity ) {
        Divvy_ALL_Stations->Capacity = Divvy_ALL_Stations->Capacity * 2;
        Divvy_ALL_Stations->Divvy_Station = realloc(Divvy_ALL_Stations->Divvy_Station, Divvy_ALL_Stations->Capacity*sizeof(struct Divvy_Station)); }   

    // Check what part of the struct assigment we are in. Allocate memory and copy if we are on the struct part that takes in char*. If int or double, no need to allocate, just cast it. Always free file_value to avoid memory leak during next run 

    if (*file_tracker == Station_ID) { // Station ID
        Divvy_ALL_Stations->Divvy_Station[*index_tracker].Station_ID = (char*) malloc(length*sizeof(char));
        strcpy(Divvy_ALL_Stations->Divvy_Station[*index_tracker].Station_ID, file_value);
        free(file_value);  
        (*file_tracker)++;}

    else if (*file_tracker == Capacity) { // Capacity 
        Divvy_ALL_Stations->Divvy_Station[*index_tracker].Capacity = atoi(file_value);
        free(file_value);
        (*file_tracker)++;}

    else if (*file_tracker == Latitude) { // Latitude
        Divvy_ALL_Stations->Divvy_Station[*index_tracker].Latitude = atof(file_value);
        free(file_value); // Since turn into double and can't access char* later on
        (*file_tracker)++;}

    else if (*file_tracker == Longtide) { // Longtitude
        Divvy_ALL_Stations->Divvy_Station[*index_tracker].Longtitude = atof(file_value);
        free(file_value); // Since turn into double and can't access char* later on
        (*file_tracker)++;}  

    else if (*file_tracker == Name) { // Name
        file_value[strcspn(file_value, "\n")] = '\0'; // Rid of new line 

        int leading_spaces = strspn(file_value, " \t"); // Rid of initial leading space
        char* trimmed_name = file_value + leading_spaces;

        int trimmed_length = strlen(trimmed_name) + 1;

        Divvy_ALL_Stations->Divvy_Station[*index_tracker].Name =  (char*) malloc(trimmed_length*sizeof(char));
        strcpy(Divvy_ALL_Stations->Divvy_Station[*index_tracker].Name, trimmed_name);
        free(file_value); 
        (*file_tracker) = 0; /// Reset
        (*index_tracker)++; // Increase to move to next struct
        Divvy_ALL_Stations->Total_Station++;} // increase size

    else {
        free(file_value); } // free since not in use    
}

// Get the filename and create Divvy_ALL_Stations
static struct Divvy_ALL_Stations* Divvy_ALL_Stations_Helper(char* station_filename) {
    // Help with detemring what struct we are in during value assignment. Declared within function scope
    enum Station_Text_Type {
    Station_ID,
    Capacity,
    Latitude,
    Longtide,
    Name
    };
  
    // Initialize Divvy_ALL_Stations
    struct Divvy_ALL_Stations* Divvy_ALL_Stations = (struct Divvy_ALL_Stations*) malloc(sizeof(struct Divvy_ALL_Stations));
    Divvy_ALL_Stations->Divvy_Station = (struct Divvy_Station*) malloc(10 * sizeof(struct Divvy_Station));
    Divvy_ALL_Stations->Capacity = 10;
    Divvy_ALL_Stations->Total_Station = 0;

    FILE *station_infile = fopen(station_filename, "r"); // open file
    if (station_infile == NULL) { // if error, free allocated memory and return NULL
        printf("ERROR: File unable to be open Divvy Station file");
        free(Divvy_ALL_Stations->Divvy_Station);
        free(Divvy_ALL_Stations);
        return NULL;}
 
    int file_tracker = 0; // There's 5 item in total
    int index_tracker = 0;
    while (!feof(station_infile)) {
        char* file_value = (char*) calloc(256,sizeof(char));
        int is_valid;

        // Ensure allocated file name gets free if hit the end of file
        if (feof(station_infile)) {
            free(file_value);
            break;}

        if (file_tracker == Name) {
            if (fgets(file_value,256,station_infile) == NULL) {
                printf("ERROR: fgets is unsuccessful");
                free(file_value);
                break;}
         } 
             
        else {    
            is_valid = fscanf(station_infile,"%s", file_value);
            if (is_valid == 0 ){
                printf("ERROR: scan is unsuccessful");
                free(file_value);
                if (feof(station_infile)) {
                     break; } // Break if hit EOF
                continue;}

            if (feof(station_infile)) {
                free(file_value);
                break;}    
        }
        Assigning_Value_Divvy_All_Stations(Divvy_ALL_Stations, file_value, &file_tracker, &index_tracker);
    } 
    fclose(station_infile);
    return Divvy_ALL_Stations;}


//
// Access Divvy Bike Trip file and put content into Divvy_All_Bikes Struct
//


// Handle the act of assigning value to the indiviual structs of Divvy_ALL_Bike_Trips (outer and inner)
static void Assigning_Value_Divvy_ALL_Bike_Trips(struct Divvy_ALL_Bike_Trips* Divvy_ALL_Bike_Trips, char* file_value, int* file_tracker, int*index_tracker){
    
    // Help with determining what struct we are in during value assignment. Declared within scope to avoid global variable
    enum Bike_Trip_Text_Type {
    Trip_ID,
    Bike_ID,
    Start_Station_ID,
    End_Station_ID,
    Trip_Duration,
    Start_Time};    

    int length = strlen(file_value) + 1; // Plus 1 for null terminator

    // If run out of space, double capacity
    if (*index_tracker >= Divvy_ALL_Bike_Trips->Capacity ) {
        Divvy_ALL_Bike_Trips->Capacity = Divvy_ALL_Bike_Trips->Capacity * 2;
        Divvy_ALL_Bike_Trips->Divvy_Bike_Trip = realloc(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip, Divvy_ALL_Bike_Trips->Capacity*sizeof(struct Divvy_Bike_Trip)); }   

    // Check what part of the struct assigment we are in. Allocate memory and cope if  we are on the struct part that takes in char*. If int, no need to allocate, just cast it. Always free file_value to avoid memory leak during next run 
    if (*file_tracker == Trip_ID) { 
        Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[*index_tracker].Trip_ID = (char*) malloc(length*sizeof(char));
        strcpy(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[*index_tracker].Trip_ID, file_value);
        free(file_value);
        (*file_tracker)++;}

    else if (*file_tracker == Bike_ID) { 
        Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[*index_tracker].Bike_ID = (char*) malloc(length*sizeof(char));
        strcpy(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[*index_tracker].Bike_ID, file_value);
        free(file_value);
        (*file_tracker)++;}

    else if (*file_tracker == Start_Station_ID ){ 
        Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[*index_tracker].Start_Station_ID= (char*) malloc(length*sizeof(char));
        strcpy(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[*index_tracker].Start_Station_ID, file_value);
        free(file_value);            
        (*file_tracker)++;}

    else if (*file_tracker == End_Station_ID) { 
        Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[*index_tracker].End_Station_ID= (char*) malloc(length*sizeof(char));
        strcpy(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[*index_tracker].End_Station_ID, file_value);
        free(file_value);            
        (*file_tracker)++;}  

    else if (*file_tracker == Trip_Duration) { 
         Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[*index_tracker].Trip_Duration = atoi(file_value);
        (*file_tracker)++;
        free(file_value);}   

    else if (*file_tracker == Start_Time) { 
        Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[*index_tracker].Start_Time = (char*) malloc(length*sizeof(char));
        strcpy(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[*index_tracker].Start_Time, file_value);
        free(file_value);  
        (*file_tracker) = 0; /// Reset since were are now moving to the next line
        (*index_tracker)++; // Increase to move to next struct
        Divvy_ALL_Bike_Trips->Total_Trips++;} // increase size
    
        else {
            free(file_value);} // free since not use at all
          
}
// Get the filename and create Divvy_ALL_Bike_Trips
static struct Divvy_ALL_Bike_Trips* Divvy_ALL_Bikes_Helper(char* trip_filename) {
    // Initialize Divvy_ALL_Bike_Trips
    struct Divvy_ALL_Bike_Trips* Divvy_ALL_Bike_Trips = (struct Divvy_ALL_Bike_Trips*) malloc(sizeof(struct Divvy_ALL_Bike_Trips));
    Divvy_ALL_Bike_Trips->Divvy_Bike_Trip = (struct Divvy_Bike_Trip*) malloc(10* sizeof(struct Divvy_Bike_Trip));
    Divvy_ALL_Bike_Trips->Capacity = 10;
    Divvy_ALL_Bike_Trips->Total_Trips = 0;
    
    FILE *trip_infile = fopen(trip_filename,"r"); // open file
    if (trip_infile == NULL) {
        printf("ERROR: File unable to be open Divvy Station file"); // if error, free allocated memory and return NULL
        free(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip);
        free(Divvy_ALL_Bike_Trips);
        return NULL;}
 
    int file_tracker = 0; // There's 6 item in total
    int index_tracker = 0;

    while (!feof(trip_infile)) {
        char* file_value = (char*) calloc(256, sizeof(char));
        int is_valid = fscanf(trip_infile,"%s", file_value);

        // Ensure allocated file name gets free oif hit the end of file
        if (feof(trip_infile)) {
            free(file_value);
            break;}

        if (is_valid == 0) {
            printf("ERROR: scan is unsuccessful");
            free(file_value);
            if (feof(trip_infile)) {
                break;  // Hit EOF, exit cleanly
            }
            continue;}

        Assigning_Value_Divvy_ALL_Bike_Trips(Divvy_ALL_Bike_Trips,file_value,&file_tracker,&index_tracker); // assigne value to Divvy_ALL_Bike_Trips
        
    } 
    fclose(trip_infile);
    return Divvy_ALL_Bike_Trips;
}

//
// Free memory allocated to Divvy_ALL_Stations
//
static void Free_Divvy_ALL_Stations(struct Divvy_ALL_Stations* Divvy_ALL_Stations){
    for (int i = 0; i < Divvy_ALL_Stations->Total_Station; i++) { // Free inner first (char*)
        free(Divvy_ALL_Stations->Divvy_Station[i].Station_ID);
        free(Divvy_ALL_Stations->Divvy_Station[i].Name);     
    }

    free(Divvy_ALL_Stations->Divvy_Station); // Free outside
    free(Divvy_ALL_Stations);
}    

//
// Free memory allocated to Divvy_ALL_Bike_Trips
//
static void Free_Divvy_ALL_Bike_Trips(struct Divvy_ALL_Bike_Trips* Divvy_ALL_Bike_Trips){
    for (int i = 0; i < Divvy_ALL_Bike_Trips->Total_Trips; i++) { // Free inner first (char*)
        free(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[i].Bike_ID);
        free(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[i].Trip_ID);
        free(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[i].Start_Station_ID);
        free(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[i].End_Station_ID);
        free(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[i].Start_Time);
    }
    free(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip); // Free outside
    free(Divvy_ALL_Bike_Trips);
}  

//
// Main: Process user inputted file, starting with station file, then the trip bike file. Once successfull loaded, process user commands; Loop until input is #. Free memory during exit
// 
// Following command and it's purpose;
//      stats: Quick statistics, printing the total number of stations, bike trip, and total bike capacity
//      durations: Print summary of bike durations; spilt into 5 categories: 
//      starting: Print the histogram of starting times of bikes trip based on the hour (in military format)
//      nearme: Find stations near the given position (lat, lon) given a scope and print out the stations in order of nearest to farthest. Print 'none found' if not found 
//      stations: Lists all stations in alphabetical order by name, including name, station ID, position (latitude, longitude), capacity, and the total # of bike trips
//      find Some_Station: Find stations with that matches subtring of the given Some_Station. Then, print in alphabetical order by name. If none is found, print "none found"
//      #: Exit program

int main() {
    
  char* station_filename = (char*) malloc (256 * sizeof(char));  // Get station file from user; Use dynamic array as required
  printf("** Divvy Bike Data Analysis **\n\n");
  printf("Please enter name of stations file>\n");
  scanf("%s", station_filename); 
  struct Divvy_ALL_Stations* Divvy_ALL_Stations = Divvy_ALL_Stations_Helper(station_filename); // Create Divvy_ALL_Stations
  if (Divvy_ALL_Stations == NULL) { // If failed, exit
    free(station_filename);
    return 0;}

  printf("Please enter name of bike trips file>\n");
  char* trip_filename = (char*) malloc (256 * sizeof(char));  // Get trip file from user; Use dynamic array as required
  scanf("%s", trip_filename);
  struct Divvy_ALL_Bike_Trips* Divvy_ALL_Bike_Trips = Divvy_ALL_Bikes_Helper(trip_filename); // Create Divvy_ALL_Bike_Trips
  if (Divvy_ALL_Bike_Trips == NULL){ // If failed, exit
    free(trip_filename);
    return 0;}

    while (true) {
        char* command = (char*) malloc(20 * sizeof(char)); // Allocate for command; Use dynamic array as required
        printf("Enter command (# to stop)>\n");
        scanf("%s",command);

        // Compare input with preexisitng command
        int is_end_command = strcmp("#",command);
        int is_stats_command = strcmp("stats",command);
        int is_durations_command = strcmp("durations",command);
        int is_starting_command = strcmp("starting",command);
        int is_nearme_command = strcmp("nearme",command);
        int is_stations_command = strcmp("stations",command);
        int is_find_park_command = strcmp("find",command);
        free(command); // Free for next command

        if (is_end_command == 0) {break;} 

        else if (is_stats_command == 0) { Stats_Helper(Divvy_ALL_Bike_Trips, Divvy_ALL_Stations);}

        else if (is_durations_command == 0) { Durations_Helper(Divvy_ALL_Bike_Trips);}

        else if (is_starting_command == 0) { Starting_Helper(Divvy_ALL_Bike_Trips);}

        else if (is_nearme_command == 0) { Nearme_Helper(Divvy_ALL_Stations);}

        else if (is_stations_command == 0) { Print_Stations_Helper(Divvy_ALL_Stations,Divvy_ALL_Bike_Trips);}

        else if (is_find_park_command == 0) { Find_Stations_Helper(Divvy_ALL_Stations,Divvy_ALL_Bike_Trips);}

        else {printf("** Invalid command, try again...\n\n");}
    }

    printf("\n");
    printf("** Done **\n");

    //Free Memory
    Free_Divvy_ALL_Stations(Divvy_ALL_Stations);
    Free_Divvy_ALL_Bike_Trips(Divvy_ALL_Bike_Trips);
    free(station_filename);
    free(trip_filename);
}