/*
Title: Game.cpp
Author: Ezra Medina
Date: 17 April 2025
Desc: .cpp for Game.h file
*/
#include "Game.h"

// Name: Game(string filename) - Overloaded Constructor
// Description: Creates a new Game
// Preconditions: None
// Postconditions: Initializes all game variables to defaults (constants)
// including m_myHero (null), mapFile (passed value), craftFile (passed)
// and starting area (START_AREA)
Game::Game(string mapName, string craftName){
    
    //sets the name of hero to NULL
    m_myHero = NULL;

    //sets the area file to the map name
    m_areaFile = mapName;

    //sets craft file to the craftname
    m_craftFile = craftName; 

    //sets the current area to the start area
    m_curArea = START_AREA;
}

// Name: ~Game
// Description: Destructor
// Preconditions: None
// Postconditions: Deallocates anything dynamically allocated
//                 in Game
Game::~Game(){

    //deletes the inventory
    for(unsigned int i = 0; i < m_items.size(); i++){
        delete m_items.at(i);
    }

    //deletes the areas
    for(unsigned int i = 0; i < m_areas.size(); i++){
        delete m_areas.at(i);
    }

    //deletes the hero
    delete m_myHero;
}

// Name: LoadMap()
// Description: Reads area data from the map file and dynamically
//             creates Area objects. Inserts each new Area into
//             m_myMap in the order encountered.
// Preconditions: m_mapFile is set to a valid filename;
//             the file exists and is formatted correctly.
// Postconditions: m_myMap contains all loaded Area pointers;
//             file stream is closed.
void Game::LoadMap(){

    //variables
    string ID;
    string name;
    string desc;
    string n_id;
    string s_id;
    string e_id;
    string w_id;
    ifstream inputStream;

    //opens the file
    inputStream.open(m_areaFile);


    //gets each part of the map
    while(getline(inputStream, ID, DELIMITER) && getline(inputStream, name, DELIMITER) && getline(inputStream, desc, DELIMITER) &&
        getline(inputStream, n_id, DELIMITER) && getline(inputStream, e_id, DELIMITER) && getline(inputStream, s_id, DELIMITER) 
        && getline(inputStream, w_id)){
            
            //pushes back a new area
            m_areas.push_back(new Area(stoi(ID), name, desc, stoi(n_id), stoi(e_id), stoi(s_id), stoi(w_id)));
        }

    //closes the file
    inputStream.close();

    //print statements
    cout << m_areas.at(m_curArea)->GetName() << endl;
    cout << m_areas.at(m_curArea)->GetDesc() << endl;
    cout <<'\n' << endl;
}

// Name: LoadCraft()
// Description: Reads crafting definitions from the craft file and
//              creates Item objects. Parses each line into an
//              item name and its requirement list.
// Preconditions: m_craftFile is set to a valid filename;
//              the file exists and uses DELIMITER.
// Postconditions: m_items contains new Item pointers for
//              every recipe; file stream is closed.
void Game::LoadCraft(){
    
    //variables
    string product;
    string req1;
    string req2;
    string req3;
    string req4;
    string line;
    vector<string> requirements;
    ifstream inputStream;

    //opens file
    inputStream.open(m_craftFile);

    //gets each part of the craft item using stringstream
    while(getline(inputStream, line)){
            stringstream ss(line);
            getline(ss, product, DELIMITER);
            getline(ss, req1, DELIMITER);
            getline(ss, req2, DELIMITER);
            getline(ss, req3, DELIMITER);
            getline(ss, req4, DELIMITER);
            requirements.push_back(req1);
            requirements.push_back(req2);
            requirements.push_back(req3);
            requirements.push_back(req4);
            Item *myItems = new Item(product, requirements);
            m_items.push_back(myItems);
            requirements.clear();
        }
    
    //closes file
    inputStream.close();
}

// Name: HeroCreation()
// Description: Prompts the player to enter a hero name and
//              constructs a new Hero.
// Preconditions: Standard input (cin) is available.
// Postconditions: m_myHero points to a newly allocated Hero
//              with the entered name.
void Game::HeroCreation(){
    
    //variables
    string name;

    //print statements and gets hero names
    cout << "Welcome to UMBC Runescape!" << endl;
    cout << "Enter Your Hero's Name: ";
    getline(cin, name);

    //creates new hero
    m_myHero = new Hero(name);
    
    //print statements
    cout << "Hello " << m_myHero->GetName() <<", welcome to Runescape\n" << endl;
}

// Name: Look()
// Description: Displays the current Area’s name, description,
//              and possible exits.
// Preconditions: m_curArea is a valid index into m_myMap.
// Postconditions: Current area details are printed to stdout.
void Game::Look(){

    //print statments
    cout << '\n' << endl;
    m_areas.at(m_curArea)->PrintArea();
}

// Name: StartGame()
// Description: Initializes game flow by loading map and crafting
//              data, creating the hero, then showing the
//              starting area and entering the main loop.
// Preconditions: m_mapFile and m_craftFile are set; files exist.
// Postconditions: Game state is initialized and Action() is called.
void Game::StartGame(){

    //Calls HeroCreation to make a new hero
    HeroCreation();

    //Loads The Map
    LoadMap();

    //Loads all the craftable items
    LoadCraft();

    //Runs action
    Action();
}

// Name: Action()
// Description: Presents the player with the main menu
//              (Look, Move, Use Area, Craft, Inventory, Quit)
//              and drives game interactions until the player quits.
// Preconditions: Hero and map are initialized.
// Postconditions: Continues looping until user selects Quit.
void Game::Action(){

    //variables
    int choice = 0;

    //nested do-while loop
    do{
        do{
            //print statements and input statments
            cout << "What Would You Like To Do?" << endl;
            cout << "1. Look" << endl;
            cout << "2. Move" << endl;
            cout << "3. Use Area" << endl;
            cout << "4. Craft Item" << endl;
            cout << "5. Display Inventory" << endl;
            cout << "6. Quit" << endl;

            //inputs choice
            cin >> choice;

            //switch statments
            switch(choice){
                case 1:
                    //Looks if 1
                    Look();
                    break;
                    

                case 2:
                    //Moves if 2
                    Move();
                    break;
                
                case 3:
                    //Uses the Area if 3
                    UseArea();
                    break;
                
                case 4:
                    //Crafts Item if 4
                    CraftItem();
                    break;

                case 5:
                    //Loads Your Inventory if 5
                    m_myHero->DisplayInventory();
                    break;

                    //Exits if 6
                case 6:
                    cout << "\nGood Bye!" << endl;
                    break;

                default:
                    //everything else
                    cout << "\nInvalid Input. Try again. \n" << endl;
        }
        }while(choice < 1 || choice > 6);
    }while(choice != 6);
    cout << endl;
}

// Name: Move()
// Description: Prompts the player for a direction (N/E/S/W),
//              validates the move, updates m_curArea, and
//              calls Look() to show the new area.
// Preconditions: m_curArea is valid; m_myMap contains
//              adjacent Area pointers.
// Postconditions: m_curArea is updated to the new area index.
void Game::Move(){

    //variables
    char move;
    int newArea;

    //do while loop
    do{
        //print statements and get functions
        cout << "\nWhat Direction would you like to move? (N E S W)?" << endl;
        cin >> move;

        //sets newArea to the m_area
        newArea = m_areas.at(m_curArea)->CheckDirection(move);

        //if you can move in this direction
        if(newArea >= 0){
            m_curArea = newArea;
            cout << '\n' << endl;
            m_areas.at(m_curArea)->PrintArea();
            return;
        }

        //runs if you cannot move in that direction
        else{
            cout << "\nCannot move in this direction\n" << endl;
        }
    }while(newArea == -1);
}

// Name: CraftItem()
// Description: Displays all craftable items, prompts for a selection,
//              and attempts crafting via Hero’s CanCraft/Craft methods.
// Preconditions: m_items is populated with Item pointers.
// Postconditions: If crafting succeeds, inventory is
//              updated; otherwise prints error.
void Game::CraftItem(){
    
    //variables
    int craft;
    string item;
    vector<string> requirements;
    int counter = 1;
    
    //print statments
    cout << "\n*****Crafts*****" << endl;

    //displays your current inventory
    for(unsigned int i = 0; i < m_items.size(); i++){
        item = m_items.at(i)->GetName();
        cout << counter << ": " << item << endl;
        counter++;
    }
    cout << endl;

    //do while loop to get craft
    do{
        cout << "What would you like to craft?" << endl;
        cin >> craft;
        craft = craft - 1;
        if(craft >= (int) m_items.size() || craft < 0){
            cout << "\nInvalid Input. Please Try again\n" << endl;
        }
    }while(craft >= (int) m_items.size() || craft < 0);

    //calls Craft Function
    m_myHero->Craft(m_items.at(craft)->GetName(), m_items.at(craft)->GetReq());

}

// Name: UseArea()
// Description: Prompts the player to choose a search action
//              (Raw, Natural, Food, Hunt)
//              and forwards that request to the Hero.
// Preconditions: Hero exists and has methods Raw/Natural/Food/Hunt.
// Postconditions: One gather action is performed and the result printed.
void Game::UseArea(){
    
    //variable
    int choice = 0;

        //do-while loop
        do{
            
            //print statements and input statments
            cout << "\nWhat Would You Like To Look For?" << endl;
            cout << "1. Raw Materials (Mining)" << endl;
            cout << "2. Natrual Resources (Woodcutting/Foraging)" << endl;
            cout << "3. Food (Fishing/Farming)" << endl;
            cout << "4. Hunt" << endl;

            //inputs choice
            cin >> choice;

            //switch statments
            switch(choice){
                case 1:
                    //Displays Ciphers if 1
                    m_myHero->Raw();
                    break;
                    

                case 2:
                    //Encrypts if 2
                    m_myHero->Natural();
                    break;
                
                case 3:
                    //Decrypts if 3
                    m_myHero->Food();
                    break;
                
                case 4:
                    //Exports if 4
                    m_myHero->Hunt();
                    break;

                default:
                    //everything else
                    cout << "\nInvalid Input. Try again. \n" << endl;
        }
        }while(choice < 1 || choice > 4);
    cout << endl;
}