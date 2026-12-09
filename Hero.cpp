/*
Title: Hero.cpp
Author: Ezra Medina
Date: 17 April 2025
Desc: A .cpp file of the Hero.h file
*/

#include "Hero.h"

// Name: Hero(const string& name)
// Description: Constructs a new Hero with the specified name.
// Preconditions: name must be a valid, non‐empty string.
// Postconditions: m_name is initialized; inventory map is empty.
Hero::Hero(const string& name){
    m_name = name;
}

// Name: ~Hero()
// Description: Destructor for Hero.
// Preconditions: None.
// Postconditions: Releases any dynamically allocated items in Hero.
//                 None in this case.
Hero::~Hero(){}

// Name: GetName()
// Description: Retrieves the hero’s name.
// Preconditions: None.
// Postconditions: Returns the value of m_name.
string Hero::GetName() const{return m_name;}

// Name: SetName(const string& name)
// Description: Updates the hero’s name.
// Preconditions: name must be a valid string.
// Postconditions: m_name is set to the new value.
void Hero::SetName(const string& name){m_name = name;}


// Name: DisplayInventory()
// Description: Prints the hero’s current inventory using overloaded << operator
// Preconditions: Inventory map has been initialized.
// Postconditions: Inventory contents are displayed.
void Hero::DisplayInventory()const{

    //print statements
    if(m_inventory.GetSize() == 0){
        cout << "\nNothing to display\n" << endl;
        return;
    }
    //print statements
    cout << "******* INVENTORY *******" << endl;
    cout << m_inventory << endl;
}

// Name: CollectItem(const string& item)
// Description: If the item exists, in m_inventory, uses Update to increment quantity
//              If the item does not exist in m_inventory, inserts it.
// Preconditions: item must be a valid item name.
// Postconditions: Inventory count for item is incremented by 1.
// Note: Uses try and catch (const out_of_range&) and inserts if caught.
void Hero::CollectItem(const string& item){

    //try statement
    try{
        m_inventory.Update(item, m_inventory.ValueAt(item) + 1);

    //inserts the item if it's out of range
    }catch(const out_of_range&){
        m_inventory.Insert(item, 1);
    }
}

// Name: CanCraft(const vector<string>& requirements)
// Description: Iterators through the requirements to see if they have quantity in m_inventory
// Preconditions: Requirements vector populated with item names.
// Postconditions: Returns true if every required item has count ≥1.
// Note: Uses try and catch (const out_of_range&) and returns false if caught.
bool Hero::CanCraft(const vector<string>& requirements)const{

    //variables
    int counter = 0;

    //try statement
    try{
        //for loop
        for(unsigned int i = 0; i < requirements.size(); i++){

            //adds to counter
            if(requirements.at(i) == "None" || m_inventory.ValueAt(requirements[i]) >= 1){
                counter++;
            }
        }
        //returns true if all the elements are availible
        if(counter == 4){
            return true;
        }
        //returns false otherwise
        return false;

    //catches anything out of range
    }catch(const out_of_range&){
        return false;
    }
}

// Name: Craft(const string& result, const vector<string>& requirements)
// Description: Consumes the listed requirements and adds the
//              crafted "result" (iterates through requirements and Updates)
// Preconditions: Call to CanCraft(requirements) must return true.
// Postconditions: Each requirement’s count is decremented by 1;
//                 Result of crafting is added.
void Hero::Craft(const string& result, const vector<string>& requirements){

    //if the inventory is empty
    if(m_inventory.GetSize() == 0){
        cout << "\nCannot craft " << result << " right now\n" << endl;
        return;
    }

    //if we can craft the items
    if(CanCraft(requirements)){
        for(unsigned int i = 0; i < requirements.size(); i++){
            if(requirements.at(i) != "None"){
                m_inventory.Update(requirements[i], (m_inventory.ValueAt(requirements[i]) - 1));
            }
        }

        //collects item
        CollectItem(result);
        
        //print statement
        cout <<'\n' << GetName() << " collected " << result << '\n' << endl;
        return;
    }
    //prints if cannot craft
    cout << "\nCannot craft " << result << " right now\n" << endl;
}

// Name: Raw()
// Description: Simulates mining for raw materials. Passes values
//              and calls Gather function.
// Preconditions: Random number generator seeded.
// Postconditions: Possibly adds a random raw material
//                 to inventory or reports none found.
void Hero::Raw(){

    //variables
    string found = " mined and found some ";
    string notFound = " mined and could not find anything";
    
    //calls gather
    Gather(RawProducts, notFound, found);
}

// Name: Natural()
// Description: Simulates foraging for natural resources. Passes values
//              and calls Gather function.
// Preconditions: Random number generator seeded.
// Postconditions: Possibly adds a random natural resource
//                 or reports none found.
void Hero::Natural(){

    //variables
    string found = " foraged and found some ";
    string notFound = " foraged and could not find anything";
    
    //calls gather
    Gather(NaturalProducts, notFound, found);
}

// Name: Food()
// Description: Simulates gathering food items. Passes values
//              and calls Gather function.
// Preconditions: Random number generator seeded.
// Postconditions: Possibly adds a random food item or reports none found.
void Hero::Food(){

    //variables
    string found = " gathered some ";
    string notfound = " could not gather any food";
    
    //calls gather
    Gather(FoodProducts, notfound, found);
}

// Name: Hunt()
// Description: Simulates hunting for creature drops. Passes values
//              and calls Gather function.
// Preconditions: Random number generator seeded.
// Postconditions: Possibly adds a random creature drop
//                 or reports none found.
void Hero::Hunt(){
    
    //variables
    string found = " succesfully hunted a ";
    string notFound = " did not have a successful hunt";

    //calls gather
    Gather(HuntProducts, notFound, found);

}

// Name: Gather
// Description: Randomly selects an item from vector products passed.
//              If selection equals list size, prints 'noItemMsg';
//              otherwise prints foundMsg + item and adds it
//              to the hero's inventory.
// Preconditions: 'products' must contain valid item names.
// Postconditions: Inventory is incremented for the selected
//               item if found; message printed.
void Hero::Gather(const vector<string>& products, const string& noItemMsg, const string& foundMsg){
    
    //variables
    int listSize = products.size();
    int randomNumber = rand() % (listSize + 1);


    //collects item if the number is greater than 0
    if(randomNumber >= 0  && randomNumber <= 3){
        //print statement
        cout << '\n' << GetName() << foundMsg << products[randomNumber] << endl;

        //calls CollectItem
        CollectItem(products[randomNumber]);
    }

    //print statement if random number is 4
    else{
        cout << '\n' << GetName() << noItemMsg << endl;
    }
}