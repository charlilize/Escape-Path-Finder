## Description
This C++ program determines whether there is a safe path for a character to escape from **WestStairway1F** to the **Courtyard** inside the **Raccoon City Police Department (RPD)**.  
Using a **graph** representation of the building and **Depth-First Search (DFS)**, the program checks for any route that avoids rooms containing Nemesis.

---

## Input

The program takes two input files:

### 1. RPD map file (e.g., `rpd.txt`)
- Represents the layout of the first floor of the RPD as an undirected graph.  
- Each line lists two rooms that are directly connected.  


### 2. Nemesis file (e.g., `nemesis01.txt`)
- Lists rooms that contain hazards, healing items, or nothing, represented by numeric values.  
- Example (`nemesis01.txt`):
- There can be up to **4 different Nemesis files**, all using the same `rpd.txt`.

#### Meaning of the number:
- **Positive number → Nemesis / damage**  
Character *loses* that much health when entering the room.  
- **Negative number → healing item**  
Character *gains* health (because subtracting a negative adds).
- **Zero → no effect**  
Nothing happens to Jill’s health.  

---

## Output
The program prints one of the following:

- A valid escape path from `WestStairway1F` to `Courtyard` while avoiding all Nemesis rooms.  
- **"STARS"** if no such path exists.

---

## How to Run
Compile the program, then run it as:
./a.out rpd.txt nemesis01.txt


Replace `nemesis01.txt` with any Nemesis configuration file you want to test.


