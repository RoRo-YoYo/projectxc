

// << Given a  name of the stations file and the bike trips file, give a quick statistic, a summery of bike duration, all station, nearby stations, starting time histogram, and exesting station under specific command >>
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

struct Divvy_Station {
    char* Station_ID;
    int Capacity;
    double Latitude;
    double Longtitude;
    char* Name;
};
struct Divvy_ALL_Stations {
    struct Divvy_Station* Divvy_Station;
    int Total_Station;
    int Capacity;
};

struct Divvy_Bike_Trip {
    char* Trip_ID;
    char* Bike_ID;
    char* Start_Station_ID;
    char* End_Station_ID;
    int Trip_Duraction;
    char* Start_Time;
};

struct Divvy_ALL_Bike_Trips {
    struct Divvy_Bike_Trip* Divvy_Bike_Trip;
    int Total_Trips;
    int Capacity;
};

//
// Access total for bike trip and stations, calculate bike capacity, and print these
//

static void Stats_Helper(struct Divvy_ALL_Bike_Trips* Divvy_ALL_Bike_Trips, struct Divvy_ALL_Stations* Divvy_ALL_Stations){
    printf("station: %d\n",Divvy_ALL_Stations->Total_Station);
    printf("trips: %d\n",Divvy_ALL_Bike_Trips->Total_Trips);

    int bike_capacity_counter = 0;
    for (int i = 0; i < Divvy_ALL_Stations->Total_Station; i++ ) {
        bike_capacity_counter = bike_capacity_counter + Divvy_ALL_Stations->Divvy_Station[i].Capacity;
    }

    printf("total bike capacity: %d\n",bike_capacity_counter);
}


//
// Analyzes Bike Trip and paces into one of the 5 categories based on durations.
// 
static void Durations_Helper(struct Divvy_ALL_Bike_Trips* Divvy_ALL_Bike_Trips){
    int below_30_min_counter = 0;
    int between_30_min_N_60_min_counter = 0;
    int between_1hrs_N_2hrs_counter = 0;
    int between_2hrs_N_5hrs_counter = 0;
    int above_5hrs_counter = 0;

    for (int i = 0; i < Divvy_ALL_Bike_Trips->Total_Trips; i++ ) {
        int duration = Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[i].Trip_Duraction;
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

    printf("trips <= 30 mins: %d\n",below_30_min_counter);
    printf("trips 30..60 mins: %d\n",between_30_min_N_60_min_counter);
    printf("trips 1-2 hrs: %d\n",between_1hrs_N_2hrs_counter);
    printf("trips 2-5 hrs: %d\n",between_2hrs_N_5hrs_counter);
    printf("trips > 5 hrs: %d\n",above_5hrs_counter);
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
        printf("%d : %d \n", Histogram_Start_Time[i].hour, Histogram_Start_Time[i].count);}
    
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

static void Nearme_Helper(struct Divvy_ALL_Stations* Divvy_ALL_Stations, double lat, double lon, double scope) {
    if (Divvy_ALL_Stations == NULL) {
        printf("NULL");
    }
    if (Divvy_ALL_Stations->Total_Station == 0) {
        printf("No value");
    }
    bool station_found = false;
    struct Distance_N_Station_Name* nearby_stations = (struct Distance_N_Station_Name*) malloc( Divvy_ALL_Stations->Total_Station * sizeof(struct Distance_N_Station_Name));
    int nearby_stations_index = 0;

    // Go through each station to find distance. If matches scope, then add to Distance_N_Station_Name
    for (int i = 0; i < Divvy_ALL_Stations->Total_Station;i++ ) {
        double distance = distBetween2Points(Divvy_ALL_Stations->Divvy_Station[i].Latitude, Divvy_ALL_Stations->Divvy_Station[i].Longtitude, lat, lon);
        if (distance <= scope) {
            nearby_stations[nearby_stations_index].Distance = distance;
            nearby_stations[nearby_stations_index].Station_Name =  Divvy_ALL_Stations->Divvy_Station[i].Name;
            nearby_stations[nearby_stations_index].Station_ID = Divvy_ALL_Stations->Divvy_Station[i].Station_ID;
            station_found = true;
            nearby_stations_index++;}}

    printf("The following stations are within %f of (%f,%f)\n",scope,lat,lon);
    if (station_found == false) { // None if found
        printf("none found");}

    else {
        // Sort values from nearest to farthes
        qsort(nearby_stations, nearby_stations_index, sizeof(struct Distance_N_Station_Name), compare_function);

    //     // Print the station and the distance
        for (int i = 0; i < nearby_stations_index; i++) {

            printf("station %s (%s): %f miles\n", nearby_stations[i].Station_ID,nearby_stations[i].Station_Name, nearby_stations[i].Distance);
            // free(nearby_stations[i].Station_ID); // Free char* it along the way
            // free(nearby_stations[i].Station_Name); SHALLOW COPY
        }}
   
    free(nearby_stations);   // free container   
}

//
// Sort all station in alphabetical order by name. Include name, Station Id, position (lat, lot), capacity, and total number of bike trip where this station is the start or ending station (if start==end, then count as 1 trip)
//

struct Stations_Info { // Help with sorting it out
    char* Station_Name;
    char* Station_ID;
    double Latitude;
    double Longtitude;
    int Capacity;
    int Total_Bikes;
};

static int stations_compare_function(const void* x, const void* y) { // sorting function
            struct Stations_Info* A = ((struct Stations_Info*) x);
            struct Stations_Info* B = ((struct Stations_Info*) y); 

            return strcmp(A->Station_Name,B->Station_Name);
}

static struct Stations_Info* All_Stations_Helper(struct Divvy_ALL_Stations* Divvy_ALL_Stations, struct Divvy_ALL_Bike_Trips* Divvy_ALL_Bike_Trips) {
    struct Stations_Info* Stations_Info = (struct Stations_Info*) malloc( Divvy_ALL_Stations->Total_Station * sizeof(struct Stations_Info));

    for (int i = 0; i < Divvy_ALL_Stations->Total_Station; i++) {
        Stations_Info[i].Total_Bikes = 0; // Intiliazed 0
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
        printf("%s (%s) @ (%f, %f), %d capacity, %d trips\n",Stations_Info[i].Station_Name, Stations_Info[i].Station_ID,Stations_Info[i].Latitude,Stations_Info[i].Longtitude,Stations_Info[i].Capacity,Stations_Info[i].Total_Bikes);
    
        // free(Stations_Info[i].Station_Name); // Free it along the way
        // free(Stations_Info[i].Station_ID);
    }

    free(Stations_Info);  // Free Container

}




//
// Performs a case-sensitive search of the station (given by the user). Assume intput is only one word.
//


static void Find_Stations_Helper(struct Divvy_ALL_Stations* Divvy_ALL_Stations, struct Divvy_ALL_Bike_Trips* Divvy_ALL_Bike_Trips) {
    // Return the ordered Station
    struct Stations_Info* Stations_Info = All_Stations_Helper(Divvy_ALL_Stations,Divvy_ALL_Bike_Trips);

    char input[256]; // DOUBLE CHECK due to array use

    scanf("%s", input); // Take in input

    // Go through each Station, print if substring is found
    for (int i = 0; i < Divvy_ALL_Stations->Total_Station; i++) {
        char* found = strstr(Stations_Info[i].Station_Name, input); 
        if (found != NULL) { // If found, then good to print
            printf("%s (%s) @ (%f, %f), %d capacity, %d trips\n",Stations_Info[i].Station_Name, Stations_Info[i].Station_ID,Stations_Info[i].Latitude,Stations_Info[i].Longtitude,Stations_Info[i].Capacity,Stations_Info[i].Total_Bikes);}
        // free(Stations_Info[i].Station_Name); // Free it along the way
        // free(Stations_Info[i].Station_ID);
        }

    free(Stations_Info);  // Free container
}



//
// Access Divvy Station file and put content into Divvy_All_Stations Struct
//

enum Station_Text_Type {
  Station_ID,
  Capacity,
  Latitude,
  Longtide,
  Name
};

// static struct Divvy_ALL_Stations* Divvy_ALL_Stations_Helper(char* station_filename) {
//     struct Divvy_ALL_Stations* Divvy_ALL_Stations = (struct Divvy_ALL_Stations*) malloc(sizeof(struct Divvy_ALL_Stations));
//     Divvy_ALL_Stations->Divvy_Station = (struct Divvy_Station*) malloc(10 * sizeof(struct Divvy_Station));
//     Divvy_ALL_Stations->Capacity = 10;
//     Divvy_ALL_Stations->Total_Station = 0;

//     FILE *station_infile = fopen(station_filename, "r"); // open file
//     if (station_infile == NULL) {
//         printf("ERROR: File unable to be open Divvy Station file");
//         return 0;}
 
//     int file_tracker = 0; // There's 5 item in total
//     int index_tracker = 0;
//     char* file_value;
//     while (!feof(station_infile)) {
//         file_value = (char*) malloc(256*sizeof(char));
//         int is_valid;
//         size_t len = 0;
//         if (file_tracker == Name) {
//             fgets(file_value,256,station_infile);}
//         else {    
//             is_valid = fscanf(station_infile,"%s", file_value);}

//         // int is_valid  = fscanf(station_infile,"%s", file_value);
//         if (is_valid == 0) {
//             printf("ERROR: scan is unsuccessful");
//             break;}

//         // If running out of space, double capcity and reallocate
//         if (index_tracker == Divvy_ALL_Stations->Capacity ) {
//             Divvy_ALL_Stations->Capacity = Divvy_ALL_Stations->Capacity * 2;
//             Divvy_ALL_Stations->Divvy_Station = realloc(Divvy_ALL_Stations->Divvy_Station, Divvy_ALL_Stations->Capacity*sizeof(struct Divvy_Station));
//         }   

//         if (file_tracker == Station_ID) { // Station ID
//             Divvy_ALL_Stations->Divvy_Station[index_tracker].Station_ID = file_value;
//             file_tracker++;}

//         else if (file_tracker == Capacity) { // Capacity 
//             Divvy_ALL_Stations->Divvy_Station[index_tracker].Capacity = atoi(file_value);
//             free(file_value);
//             file_tracker++;}

//         else if (file_tracker == Latitude) { // Latitude
//             Divvy_ALL_Stations->Divvy_Station[index_tracker].Latitude = atof(file_value);
//             free(file_value); // Since turn into double and can't access char* later on
//             file_tracker++;}

//         else if (file_tracker == Longtide) { // Longtitude
//             Divvy_ALL_Stations->Divvy_Station[index_tracker].Longtitude = atof(file_value);
//             free(file_value); // Since turn into double and can't access char* later on
//             file_tracker++;}  

//         else if (file_tracker == Name) { // Name
//             Divvy_ALL_Stations->Divvy_Station[index_tracker].Name = file_value;
//             file_tracker = 0; /// Reset
//             index_tracker++; // Increase to move to next struct
//             Divvy_ALL_Stations->Total_Station++; // increase size
//         }   
//     } 
    
//     return Divvy_ALL_Stations;
// }

static struct Divvy_ALL_Stations* Divvy_ALL_Stations_Helper(char* station_filename) {
    struct Divvy_ALL_Stations* Divvy_ALL_Stations = (struct Divvy_ALL_Stations*) malloc(sizeof(struct Divvy_ALL_Stations));
    Divvy_ALL_Stations->Divvy_Station = (struct Divvy_Station*) malloc(10 * sizeof(struct Divvy_Station));
    Divvy_ALL_Stations->Capacity = 10;
    Divvy_ALL_Stations->Total_Station = 0;

    FILE *station_infile = fopen(station_filename, "r"); // open file
    if (station_infile == NULL) {
        printf("ERROR: File unable to be open Divvy Station file");
        return 0;}
 
    int file_tracker = 0; // There's 5 item in total
    int index_tracker = 0;
    char* file_value;
    while (!feof(station_infile)) {
        file_value = (char*) malloc(256*sizeof(char));
        int is_valid;


        if (file_tracker == Name) {
            if (fgets(file_value,256,station_infile) == NULL) {
                free(file_value);
                continue;}
        }
        else {    
            is_valid = fscanf(station_infile,"%s", file_value);}

        if (is_valid == 0 ){
            free(file_value);
            continue;
        }    

        int length = strlen(file_value);
        length = length + 1; // Plus 1 for null terminator

        if (is_valid == 0) {
            printf("ERROR: scan is unsuccessful");
            break;}

        // If running out of space, double capcity and reallocate
        if (index_tracker == Divvy_ALL_Stations->Capacity ) {
            Divvy_ALL_Stations->Capacity = Divvy_ALL_Stations->Capacity * 2;
            Divvy_ALL_Stations->Divvy_Station = realloc(Divvy_ALL_Stations->Divvy_Station, Divvy_ALL_Stations->Capacity*sizeof(struct Divvy_Station));
        }   

        if (file_tracker == Station_ID) { // Station ID
            Divvy_ALL_Stations->Divvy_Station[index_tracker].Station_ID = (char*) malloc(length*sizeof(char));
            strcpy(Divvy_ALL_Stations->Divvy_Station[index_tracker].Station_ID, file_value);
            free(file_value);  
            file_tracker++;}

        else if (file_tracker == Capacity) { // Capacity 
            Divvy_ALL_Stations->Divvy_Station[index_tracker].Capacity = atoi(file_value);
            free(file_value);
            file_tracker++;}

        else if (file_tracker == Latitude) { // Latitude
            Divvy_ALL_Stations->Divvy_Station[index_tracker].Latitude = atof(file_value);
            free(file_value); // Since turn into double and can't access char* later on
            file_tracker++;}

        else if (file_tracker == Longtide) { // Longtitude
            Divvy_ALL_Stations->Divvy_Station[index_tracker].Longtitude = atof(file_value);
            free(file_value); // Since turn into double and can't access char* later on
            file_tracker++;}  

        else if (file_tracker == Name) { // Name
            // Divvy_ALL_Stations->Divvy_Station[index_tracker].Name = file_value;
            Divvy_ALL_Stations->Divvy_Station[index_tracker].Name =  (char*) malloc(length*sizeof(char));
            strcpy(Divvy_ALL_Stations->Divvy_Station[index_tracker].Name, file_value);
            free(file_value); 
            file_tracker = 0; /// Reset
            index_tracker++; // Increase to move to next struct
            Divvy_ALL_Stations->Total_Station++; // increase size
        }   
        else {
            free(file_value); 
        }
    } 
    fclose(station_infile);
    return Divvy_ALL_Stations;
}

// static struct Divvy_ALL_Stations* Divvy_ALL_Stations_Helper(char* station_filename) {
//     struct Divvy_ALL_Stations* Divvy_ALL_Stations = (struct Divvy_ALL_Stations*) malloc(sizeof(struct Divvy_ALL_Stations));
//     Divvy_ALL_Stations->Divvy_Station = (struct Divvy_Station*) malloc(10 * sizeof(struct Divvy_Station));
//     Divvy_ALL_Stations->Capacity = 10;
//     Divvy_ALL_Stations->Total_Station = 0;

//     FILE *station_infile = fopen(station_filename, "r"); // open file
//     if (station_infile == NULL) {
//         printf("ERROR: File unable to be open Divvy Station file");
//         return 0;}
 
//     int file_tracker = 0; // There's 5 item in total
//     int index_tracker = 0;

//     while (!feof(station_infile)) {
//         char file_value[256];
//         int is_valid;
//         size_t len = 0;
//         if (file_tracker == Name) {
//             fgets(file_value,256,station_infile);}
//         else {    
//             is_valid = fscanf(station_infile,"%s", file_value);}

//         if (is_valid == 0) {
//             printf("ERROR: scan is unsuccessful");
//             break;}

//         // If running out of space, double capcity and reallocate
//         if (index_tracker == Divvy_ALL_Stations->Capacity ) {
//             Divvy_ALL_Stations->Capacity = Divvy_ALL_Stations->Capacity * 2;
//             Divvy_ALL_Stations->Divvy_Station = realloc(Divvy_ALL_Stations->Divvy_Station, Divvy_ALL_Stations->Capacity*sizeof(struct Divvy_Station));
//         }   

//         if (file_tracker == Station_ID) { // Station ID
//             Divvy_ALL_Stations->Divvy_Station[index_tracker].Station_ID = file_value;
//             file_tracker++;}

//         else if (file_tracker == Capacity) { // Capacity 
//             Divvy_ALL_Stations->Divvy_Station[index_tracker].Capacity = atoi(file_value);
//             file_tracker++;}

//         else if (file_tracker == Latitude) { // Latitude
//             Divvy_ALL_Stations->Divvy_Station[index_tracker].Latitude = atof(file_value);
//             file_tracker++;}

//         else if (file_tracker == Longtide) { // Longtitude
//             Divvy_ALL_Stations->Divvy_Station[index_tracker].Longtitude = atof(file_value);
//             file_tracker++;}  

//         else if (file_tracker == Name) { // Name
//             Divvy_ALL_Stations->Divvy_Station[index_tracker].Name = file_value;
//             file_tracker = 0; /// Reset
//             index_tracker++; // Increase to move to next struct
//             Divvy_ALL_Stations->Total_Station++; // increase size
//         }   
//     } 
    
//     return Divvy_ALL_Stations;
// }

//
// Access Divvy Bike Trip file and put content into Divvy_All_Stations Struct
//

enum Bike_Trip_Text_Type {
  Trip_ID,
  Bike_ID,
  Start_Station_ID,
  End_Station_ID,
  Trip_Duration,
  Start_Time
};

// static struct Divvy_ALL_Bike_Trips* Divvy_ALL_Bikes_Helper(char* trip_filename) {
//     struct Divvy_ALL_Bike_Trips* Divvy_ALL_Bike_Trips = (struct Divvy_ALL_Bike_Trips*) malloc(sizeof(struct Divvy_ALL_Bike_Trips));
//     Divvy_ALL_Bike_Trips->Divvy_Bike_Trip = (struct Divvy_Bike_Trip*) malloc(10* sizeof(struct Divvy_Bike_Trip));
//     Divvy_ALL_Bike_Trips->Capacity = 10;
//     Divvy_ALL_Bike_Trips->Total_Trips = 0;
    
//     FILE *trip_infile = fopen(trip_filename,"r"); // open file
//     if (trip_infile == NULL) {
//         printf("ERROR: File unable to be open Divvy Station file");
//         return 0;}
 
//     int file_tracker = 0; // There's 5 item in total
//     int index_tracker = 0;

//     while (!feof(trip_infile)) {
//         char* file_value = (char*) malloc(256*sizeof(char));
//         int is_valid = fscanf(trip_infile,"%s", file_value);

//         if (is_valid == 0) {
//             printf("ERROR: scan is unsuccessful");
//             free(file_value);
//             break;}
  
//         // If running out of space, double capcity and reallocate
//         if (index_tracker >= Divvy_ALL_Bike_Trips->Capacity ) {
//             Divvy_ALL_Bike_Trips->Capacity = Divvy_ALL_Bike_Trips->Capacity * 2;
//             Divvy_ALL_Bike_Trips->Divvy_Bike_Trip = realloc(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip, Divvy_ALL_Bike_Trips->Capacity*sizeof(struct Divvy_Bike_Trip));
//         }   

//         if (file_tracker == Trip_ID) { 
//             Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[index_tracker].Trip_ID = file_value;
//             file_tracker++;}

//         else if (file_tracker == Bike_ID) { 
//             Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[index_tracker].Bike_ID = file_value;
//             file_tracker++;}

//         else if (file_tracker == Start_Station_ID ){ 
//             Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[index_tracker].Start_Station_ID = file_value;
//             file_tracker++;}

//         else if (file_tracker == End_Station_ID) { 
//             Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[index_tracker].End_Station_ID = file_value;
//             file_tracker++;}  

//         else if (file_tracker == Trip_Duration) { 
//             Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[index_tracker].Trip_Duraction = atoi(file_value);
//             file_tracker++;
//             free(file_value);}   

//         else if (file_tracker == Start_Time) { // Name
//             Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[index_tracker].Start_Time = file_value;
//             file_tracker = 0; /// Reset
//             index_tracker++; // Increase to move to next struct
//             Divvy_ALL_Bike_Trips->Total_Trips++; // increase size
//         }   
//         else {
//             free(file_value); // free since not use at all
//         }
//     } 
//     return Divvy_ALL_Bike_Trips;
// }


static struct Divvy_ALL_Bike_Trips* Divvy_ALL_Bikes_Helper(char* trip_filename) {
    struct Divvy_ALL_Bike_Trips* Divvy_ALL_Bike_Trips = (struct Divvy_ALL_Bike_Trips*) malloc(sizeof(struct Divvy_ALL_Bike_Trips));
    Divvy_ALL_Bike_Trips->Divvy_Bike_Trip = (struct Divvy_Bike_Trip*) malloc(10* sizeof(struct Divvy_Bike_Trip));
    Divvy_ALL_Bike_Trips->Capacity = 10;
    Divvy_ALL_Bike_Trips->Total_Trips = 0;
    
    FILE *trip_infile = fopen(trip_filename,"r"); // open file
    if (trip_infile == NULL) {
        printf("ERROR: File unable to be open Divvy Station file");
        return 0;}
 
    int file_tracker = 0; // There's 5 item in total
    int index_tracker = 0;

    while (!feof(trip_infile)) {
        char* file_value = (char*) malloc(256*sizeof(char));
        int is_valid = fscanf(trip_infile,"%s", file_value);


        if (is_valid == 0) {
            printf("ERROR: scan is unsuccessful");
            free(file_value);
            break;}

        int length = strlen(file_value);
        length = length + 1; // Plus i for null terminator  

        // If running out of space, double capcity and reallocate
        if (index_tracker >= Divvy_ALL_Bike_Trips->Capacity ) {
            Divvy_ALL_Bike_Trips->Capacity = Divvy_ALL_Bike_Trips->Capacity * 2;
            Divvy_ALL_Bike_Trips->Divvy_Bike_Trip = realloc(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip, Divvy_ALL_Bike_Trips->Capacity*sizeof(struct Divvy_Bike_Trip));
        }   

        if (file_tracker == Trip_ID) { 
            Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[index_tracker].Trip_ID = (char*) malloc(length*sizeof(char));
            strcpy(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[index_tracker].Trip_ID, file_value);
            free(file_value);
            file_tracker++;}

        else if (file_tracker == Bike_ID) { 
            Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[index_tracker].Bike_ID = (char*) malloc(length*sizeof(char));
            strcpy(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[index_tracker].Bike_ID, file_value);
            free(file_value);
            file_tracker++;}

        else if (file_tracker == Start_Station_ID ){ 
            Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[index_tracker].Start_Station_ID= (char*) malloc(length*sizeof(char));
            strcpy(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[index_tracker].Start_Station_ID, file_value);
            free(file_value);            
            file_tracker++;}

        else if (file_tracker == End_Station_ID) { 
            Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[index_tracker].End_Station_ID= (char*) malloc(length*sizeof(char));
            strcpy(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[index_tracker].End_Station_ID, file_value);
            free(file_value);            
            file_tracker++;}  

        else if (file_tracker == Trip_Duration) { 
            Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[index_tracker].Trip_Duraction = atoi(file_value);
            file_tracker++;
            free(file_value);}   

        else if (file_tracker == Start_Time) { // Name
            Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[index_tracker].Start_Time = (char*) malloc(length*sizeof(char));
            strcpy(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[index_tracker].Start_Time, file_value);
            free(file_value);  
            file_tracker = 0; /// Reset
            index_tracker++; // Increase to move to next struct
            Divvy_ALL_Bike_Trips->Total_Trips++; // increase size
        }   
        else {
            free(file_value); // free since not use at all
        }
    } 
    fclose(trip_infile);
    return Divvy_ALL_Bike_Trips;
}

int main() {
    
  char* station_filename = (char*) malloc (256 * sizeof(char));  // DOUBLE CHECK due to array use
 
  scanf("%s", station_filename);
  struct Divvy_ALL_Stations* Divvy_ALL_Stations = Divvy_ALL_Stations_Helper(station_filename);

  char* trip_filename = (char*) malloc (256 * sizeof(char));  // DOUBLE CHECK due to array use
  scanf("%s", trip_filename);
  struct Divvy_ALL_Bike_Trips* Divvy_ALL_Bike_Trips = Divvy_ALL_Bikes_Helper(trip_filename);

    // char command[20];
    int is_end_command = 1; // Initiliaze to some number
    while (is_end_command != 0) {
        char* command = (char*) malloc(20 * sizeof(char)); // Allocate for command
        printf("Enter command (# to stop)>\n");
        scanf("%s",command);
        is_end_command = strcmp("#",command);
        int is_stats_command = strcmp("stats",command);
        int is_durations_command = strcmp("durations",command);
        int is_starting_command = strcmp("starting",command);
        int is_nearme_command = strcmp("nearme",command);
        int is_stations_command = strcmp("stations",command);
        int is_find_park_command = strcmp("find park",command);
        free(command);

        if (is_stats_command == 0) {
            Stats_Helper(Divvy_ALL_Bike_Trips, Divvy_ALL_Stations);
        }

        else if (is_durations_command == 0){
            Durations_Helper(Divvy_ALL_Bike_Trips);
        }
        else if (is_starting_command == 0) {
            Starting_Helper(Divvy_ALL_Bike_Trips);
        }
        else if (is_nearme_command == 0) {
            double lat, lon, scope;
            int read = scanf("%lf %lf %lf", &lat, &lon, &scope);
            if (read != 3) {
                printf("FAILED");}
            else {
                // printf("Scanned: %d values — lat = %lf, lon = %lf, scope = %lf\n", read, lat, lon, scope);
                Nearme_Helper(Divvy_ALL_Stations, lat, lon, scope);}

        }
        else if (is_stations_command == 0) {
            Print_Stations_Helper(Divvy_ALL_Stations,Divvy_ALL_Bike_Trips);
        }
        else if (is_find_park_command == 0) {
            Find_Stations_Helper(Divvy_ALL_Stations,Divvy_ALL_Bike_Trips);
        }
    }

    // Free Memory
    for (int i = 0; i < Divvy_ALL_Bike_Trips->Total_Trips; i++) {
        free(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[i].Bike_ID);
        free(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[i].Trip_ID);
        free(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[i].Start_Station_ID);
        free(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[i].End_Station_ID);
        free(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[i].Start_Time);
    }

    for (int i = 0; i < Divvy_ALL_Stations->Total_Station; i++) {
        free(Divvy_ALL_Stations->Divvy_Station[i].Station_ID);
        free(Divvy_ALL_Stations->Divvy_Station[i].Name);     
    }

    free(Divvy_ALL_Bike_Trips->Divvy_Bike_Trip);
    free(Divvy_ALL_Bike_Trips);
    free(Divvy_ALL_Stations->Divvy_Station);
    free(Divvy_ALL_Stations);
    free(station_filename);
    free(trip_filename);
}