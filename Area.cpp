/*
Title: Area.cpp
Author: Ezra Medina
Date: 17 April 2025
Desc: .cpp of the Area.h file
*/

#include "Area.h"

//Name: Area (Overloaded Constructor)
//Precondition: Must have valid input for each part of a area
// First int is the unique identifier for this particular area.
// The first string is the name of the area
// The second string is the description of the area
// The last four ints are the unique identifier for adjacent areas
//     (-1 = no path)
// North, East, South, and West
//Postcondition: Creates a new area
Area::Area(int ID, string name, string desc, int myN, int myE, int myS, int myW){
    m_ID = ID;
    m_name = name;
    m_desc = desc;
    m_direction[0] = myN;
    m_direction[1] = myE;
    m_direction[2] = myS;
    m_direction[3] = myW;
}

//Name: GetName
//Precondition: Must have valid area
//Postcondition: Returns area name as string
string Area::GetName(){return m_name;}

//Name: GetID
//Precondition: Must have valid area
//Postcondition: Returns area id as int
int Area::GetID(){return m_ID;}

//Name: GetDesc
//Precondition: Must have valid area
//Postcondition: Returns area desc as string
string Area::GetDesc(){return m_desc;}

//Name: CheckDirection
//Precondition: Must have valid area
//You pass it a char (N/n, E/e, S/s, or W/w) and if that is a valid exit it
//returns the ID of the area in that direction
//Postcondition: Returns id of area in that direction if the exit exists
//If there is no exit in that direction, returns -1
int Area::CheckDirection(char myDirection){

    //if the direction is North
    if(myDirection == 'n' || myDirection == 'N'){
            return m_direction[n];
    }

    //if the direction is East
    if(myDirection == 'e' || myDirection == 'E'){
        return m_direction[e];
    }

    //if the direction is South
    if(myDirection == 's' || myDirection == 'S'){
        return m_direction[s];
    }

    //if the direction is West
    if(myDirection == 'w' || myDirection == 'W'){
        return m_direction[w];
    }

    return -1;
}

//Name: PrintArea
//Precondition: Area must be complete
//Postcondition: Outputs the area name, area desc, then possible exits
void Area::PrintArea(){
    
    //variables
    int counter = 0;

    //print statements
    cout << m_name << endl;
    cout << m_desc << endl;
    cout << "Possible Exits: ";

    //for loop to detail exits
    for(int i = 0; i < 4; i++){
        if(m_direction[i] != -1){
            if(i == 0){
                cout << " N ";
                counter++;
            }
            if(i == 1){
                cout << " E ";
                counter++;
            }
            if(i == 2){
                cout << " S ";
                counter++;
            }
            if(i == 3){
                cout << " W ";
                counter++;
            }
    }
    }
    
    //if there are no exits
    if(counter == 0){
        cout << " None ";
    }
    cout << '\n' << endl;
}