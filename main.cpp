/*
    Name: Charlize Angeles, 5007982234, 1001, Assignment 8
    Description: Program based on Resident Evil 3 where you have to find a path (using DFS & graph) for Jill to escape to the courtyard, escaping Nemesis 
    Input: Map of the first floor of the Raccoon City Police Department (represented as a graph) & list of rooms where Nemesis are in
    Output: The path took to go from WestStairway1F to the Courtyard or if there's no way to the Courtyard without dying (STARS)
*/

#include <iostream>
#include <vector>
#include <unordered_map>
#include <list>
#include <fstream>

using namespace std;

bool escapeRPD (string jillsLocation, string roomNeedToReach,
    int jillsHealth, unordered_map <string, list <string>> rpdMap,
    unordered_map <string, string> &predecessor,
    unordered_map <string, int> &healthInRoom,
    unordered_map <string, int> nemesisLocations);

int main(int args, char * argv[])
{
    unordered_map <string, list<string>> rpdMap;         // Adjacency list, key (Room): value (List of neighboring rooms adjacent to key)
    unordered_map <string, int> nemesisLocations;        // Tells us if room has Nemesis (+#), healing item (-#), or nothing (0) in a key (a room)
    unordered_map <string, string> predecessor;          // Store the path that leads to the Courtyard
    unordered_map <string, int> healthInRoom;            // A visited array; maps room to what health amount she had when she entered the room

    string str1, str2;
    int tmp;
    ifstream iFile;

    // Create adjacency list (rpdMap) using the given graph from rpd.txt
    iFile.open(argv[1]);

    while (iFile >> str1 >> str2)
    {   
        // Insert edge (a room mapped to an adjacent room) into adjacency list
        rpdMap[str1].push_back(str2);
    }

    iFile.close();
    
    // Populate nemesisLocations from nemesis##.txt file
    iFile.open(argv[2]);

    while (iFile >> str1 >> str2)
    {
        // Store room location (key) mapped to Nemesis (+#), healing item (-#), or nothing (0)
        tmp = stoi(str2);
        nemesisLocations[str1] = tmp;
    }

    iFile.close();

    // Try to find a valid path to the Courtyard alive using DFS
    if (escapeRPD("WestStairway1F", "Courtyard", 20, rpdMap, predecessor, healthInRoom, nemesisLocations)) 
    {
        
        // Output the found path taken to the Courtyard
        vector<string> LIFO;                               // LIFO to help output the path
        LIFO.push_back("Courtyard");                       // Add it as the end of the entire path
        auto i = predecessor.find("Courtyard");                  
        
        // Store the correct orders of the rooms in a vector
        while (i != predecessor.end())
        {   
            LIFO.push_back(predecessor[i->first]);          // Push the predecessor of the current room i
            i = predecessor.find(i->second);                // Now find the predecessor of the adjacent room
        }
        
        // Output the list backwards as that's the path
        cout << "Path: ";                    
        for (int j = LIFO.size() - 1; j >= 0; j--)
        {
            // If at destination, don't print the arrow
            if (j == 0)               
            {
                cout << LIFO[j] << endl;
                continue;
            }
            cout << LIFO[j] << " -> ";
        }

        cout << "Somehow...I'm still alive...\n";
    }

    // If couldn't find path, Jill died
    else 
    {
        cout << "STARS!!!\n";
    }

    return 0;
}

/* DFS function to traverse through Raccoon City Police Department (represented as a graph) 
   to find the Courtyard (the exit) if possible */
bool escapeRPD(string jillsLocation, string roomNeedToReach,
    int jillsHealth, unordered_map <string, list <string>> rpdMap ,
    unordered_map <string, string> &predecessor,
    unordered_map <string , int> &healthInRoom,
    unordered_map <string , int> nemesisLocations)
{
    // Check rpdMap of current room to subtract/do nothing/add to Jill's health
    jillsHealth -= nemesisLocations[jillsLocation];
    
    // Mark visted by reassigning in HealthInRoom with the new health calculated
    healthInRoom[jillsLocation] = jillsHealth;

    // We found path => return true
    if (jillsLocation == roomNeedToReach && jillsHealth > 0)
    {
        return true;
    } 
        
    // If health is too low, Jill died and this is not a valid path
    else if (jillsHealth <= 0) 
    {
        return false;
    }

    // Iterate through all the current room's neighbors (using rpdMap)
    for (auto neighbor = rpdMap[jillsLocation].begin();
         neighbor != rpdMap[jillsLocation].end();
         neighbor++)
    {
        // Can visit this room if you have more health than a previous path that visited this room/it was never visited
        if (healthInRoom[*neighbor] < jillsHealth)
        {  
            // Go to neighbor room to check if there's a path there that leads to Courtyard 
            if (escapeRPD(*neighbor, "Courtyard", jillsHealth, rpdMap, predecessor, healthInRoom, nemesisLocations))
            {
                // Assign predecessor of this neighbor room as the current room as its a part of the valid path
                predecessor[*neighbor] = jillsLocation;
                return true;
            }       
        }
    }

    return false;
}
