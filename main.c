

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
        Histogram_Start_Time->hour = i;
        Histogram_Start_Time->count = 0;
    }
    // Go through all start time and count accordingly
    for (int i = 0; i < Divvy_ALL_Bike_Trips->Total_Trips; i++) {
        char* start_hour = Divvy_ALL_Bike_Trips->Divvy_Bike_Trip[i].Start_Time;
        // Access the hour only
        char* hour_only = strtok(start_hour, ":"); // DOUBLE CHECK LATER IF USED RIGHT
        int hour_only_int = (int) hour_only;
        Histogram_Start_Time[hour_only_int].count + 1; // Access the Add into it

    // Go through historgram and print out hours and the counts    
    for (int i = 0; i < 24; i++) {
        print("%d : %d \n", Histogram_Start_Time[i].hour,Histogram_Start_Time[i].count);}
    }
}

//
// Given a latiude, longtitude, and miles scope, return the stations nearby from nearest to farthest. If non found, print 'none found'
//
struct Distance_N_Station_Name { // Help with keeping everything when sorting
    int Distance;
    char* Station_Name;
    char* Station_ID;

};

static int compare_function(const void* x, const void* y) { // sorting function
            struct Distance_N_Station_Name* A = *((struct Distance_N_Station_Name**) x);
            struct Distance_N_Station_Name* B = *((struct Distance_N_Station_Name**) y); 

            if (A->Distance < B->Distance) {
                return -1;}
            else if (A->Distance > B->Distance){
                return 1;}
            else {
                return 0;}
};

static void Nearme_Helper(struct Divvy_ALL_Stations* Divvy_ALL_Stations, double lat, double lon, double scope) {
    bool station_found = false;
    struct Distance_N_Station_Name* nearby_stations = (int*) malloc(Divvy_ALL_Stations->Total_Station * sizeof(struct Distance_N_Station_Name));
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

    printf("The following stations are within %f of (%f,%f)",scope,lat,lon);
    if (station_found == false) { // None if found
        printf("none found");}

    else {
        // Sort values from nearest to farthest
        qsort(nearby_stations, nearby_stations_index, sizeof(struct Distance_N_Station_Name), compare_function);

        // Print the station and the distance
        for (int i = 0; i < nearby_stations_index; i++) {
            print("station %s (%s): %f miles\n", nearby_stations[i].Station_ID,nearby_stations[i].Station_Name, nearby_stations[i].Distance);}}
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
            struct Stations_Info* A = *((struct Stations_Info**) x);
            struct Stations_Info* B = *((struct Stations_Info**) y); 

            return strcmp(A->Station_Name,B->Station_Name);
};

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
        printf("%s (%s) @ (%f, %f), %d capacity, %d trips\n",Stations_Info[i].Station_Name, Stations_Info[i].Station_ID,Stations_Info[i].Latitude,Stations_Info[i].Longtitude,Stations_Info[i].Capacity,Stations_Info[i].Total_Bikes);}
}


//
// Performs a case-sensitive search of the station (given by the user). Assume intput is only one word.
//
static void Find_Stations_Helper(struct Divvy_ALL_Stations* Divvy_ALL_Stations, struct Divvy_ALL_Bike_Trips* Divvy_ALL_Bike_Trips) {
    // Return the ordered Station
    struct Stations_Info* Stations_Info = All_Stations_Helper(Divvy_ALL_Stations,Divvy_ALL_Bike_Trips);

    char input[256]; // DOUBLE CHECK due to array use
    scanf("%s", input); // Take in input

    for (int i = 0; i < Divvy_ALL_Stations->Total_Station; i++) {
        char* found = strstr(Stations_Info[i].Station_Name, input); 
        if (found != NULL) { // If found, then good to print
            printf("%s (%s) @ (%f, %f), %d capacity, %d trips\n",Stations_Info[i].Station_Name, Stations_Info[i].Station_ID,Stations_Info[i].Latitude,Stations_Info[i].Longtitude,Stations_Info[i].Capacity,Stations_Info[i].Total_Bikes);}
        }
}







int main() {
    
  char station_filename[256];  
  scanf("%s", station_filename);
  FILE *station_infile = fopen(station_filename,"r"); // open file
  if (station_infile == NULL) {
    printf("ERROR: File unable to be open Divvy Station file");
    return 0;}


  char trip_filename[256];  
  scanf("%s", trip_filename);
  FILE *trip_infile = fopen(trip_filename,"r"); // open file
  if (trip_infile == NULL) {
    printf("ERROR: File unable to be open Divvy Trip file");
    return 0;}    

    int is_end_command = 1;
    while (is_end_command != 0) {
        printf("Enter command (# to stop)>\n");
        char* command = (char*) malloc(20 * sizeof(char)); // Allocate for command
        scanf("%s",command);
        is_end_command = strcmp("mn",command);
        int is_stats_command = strcmp("stats",command);
        int is_durations_command = strcmp("durations",command);
        int is_starting_command = strcmp("starting",command);
        int is_nearme_command = strcmp("nearme",command);
        int is_stations_command = strcmp("stations",command);
        int is_find_park_command = strcmp("find park",command);

        if (is_stats_command == 0) {

        }

        else if (is_durations_command == 0){

        }
        else if (is_starting_command == 0) {

        }
        else if (is_nearme_command == 0) {

        }
        else if (is_stations_command == 0) {

        }
        else if (is_find_park_command == 0) {

        }
    }

}