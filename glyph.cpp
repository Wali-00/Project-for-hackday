#include <iostream>
#include <vector>
#include <string>
#include <cstdlib> 
#include <thread>  
#include <chrono>  

using namespace std;


void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}


void sleepMs(int milliseconds) {
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}


void typeWrite(string text, int speed = 20) {
    for (char c : text) {
        cout << c << flush;
        sleepMs(speed);
    }
    cout << endl;
}


void loadingBar() {
    cout << "\n\tSYSTEM BOOTING: [";
    for(int i=0; i<20; i++) {
        cout << "#" << flush;
        sleepMs(40);
    }
    cout << "] 100%\n";
    sleepMs(300);
}



struct Symbol {
    int id;
    string name;
    string category;
    string art[4];
    string desc;
};

vector<Symbol> db;


void initDB() {
    
    db.push_back({101, "WATER", "SURVIVAL", 
        {"  (  )   ", " ( ~~~ ) ", "  `---'  ", " [DRINK] "}, 
        "Requesting water supply."});
    
    db.push_back({102, "SHELTER", "SURVIVAL", 
        {"   /\\    ", "  /  \\   ", " /____\\  ", " | [] |  "}, 
        "Safe zone identified."});

   
    db.push_back({201, "CRITICAL", "MEDICAL", 
        {"  _|_    ", "   |     ", "  / \\    ", " BROKEN  "}, 
        "Severe injury. Need medic."});

    
    db.push_back({301, "ENEMY", "TACTICAL", 
        {"  o_o    ", "  (X)    ", "  / \\    ", " DANGER  "}, 
        "Hostiles nearby. Stay low."});
        
    db.push_back({302, "SILENCE", "TACTICAL", 
        {"   |     ", "  .|.    ", " ( . )   ", "   |     "}, 
        "Radio silence. Absolute quiet."});

    
    db.push_back({401, "RADIATION", "DANGER", 
        {"   / \\   ", "  ( * )  ", "   \\ /   ", "  TOXIC  "}, 
        "High radiation detected. Do not enter."});

    db.push_back({402, "TRAP", "DANGER", 
        {"  /   \\  ", " | {X} | ", "  \\___/  ", "  BOMB   "}, 
        "Booby trap or minefield ahead."});

    
    db.push_back({501, "LEARN", "EDUCATION", 
        {"  __ __  ", " /  V  \\ ", " |  |  | ", " \\__^__/ "}, 
        "Open book / Ready to learn."});

    db.push_back({502, "IDEA", "EDUCATION", 
        {"   ( )   ", "   .|.   ", "    |    ", "  LIGHT  "}, 
        "I have a solution / New Idea."});

    
    db.push_back({601, "STORM", "WEATHER", 
        {"  _--_   ", " (    )  ", "  `//'   ", " LIGHTN  "}, 
        "Heavy storm approaching. Seek cover."});

    db.push_back({602, "SUNNY", "WEATHER", 
        {"   \\|/   ", " --( )-- ", "   /|\\   ", "  CLEAR  "}, 
        "Weather is clear. Good visibility."});

    
    db.push_back({701, "WIFI", "TECH", 
        {"    .    ", "   ( )   ", "  (   )  ", " SIGNAL  "}, 
        "Looking for network / Connection found."});

    db.push_back({702, "HACK", "TECH", 
        {" [0 1 0] ", " [1 0 1] ", " [0 1 0] ", " ACCESS  "}, 
        "System compromised / Hacking in progress."});

    // 8. EMOTION (New)
    db.push_back({801, "PEACE", "EMOTION", 
        {"   | |   ", "  ( ^ )  ", "   \\_/   ", "  HAPPY  "}, 
        "Situation is calm / Friendly."});
}



void showLogo() {
    cout << "\n";
    cout << "\t   _____ _  __   __ _____  _    _ \n";
    cout << "\t  / ____| | \\ \\ / /|  __ \\| |  | |\n";
    cout << "\t | |  __| |  \\ V / | |__) | |__| |\n";
    cout << "\t | | |_ | |   > <  |  ___/|  __  |\n";
    cout << "\t | |__| | |__| . | | |    | |  | |\n";
    cout << "\t  \\_____|____/_|_| |_|    |_|  |_|\n";
    cout << "\t  --- THE SILENT PROTOCOL v3.0 ---\n\n";
}

void showSymbolCard(Symbol s) {
    cout << "\n\t>> TRANSMISSION RECEIVED [" << s.id << "] <<\n";
    cout << "\t------------------------------\n";
    for(int i=0; i<4; i++) cout << "\t\t" << s.art[i] << endl;
    cout << "\t------------------------------\n";
    cout << "\tMEANING: " << s.desc << endl;
    cout << "\t------------------------------\n";
}


void libraryMode() {
    while(true) {
        clearScreen();
        showLogo();
        cout << "[ DATABASE ACCESS ]\n";
        cout << "-------------------\n";
        cout << "Select Category Filter:\n\n";
        
        cout << " 1. SURVIVAL   (Basic Needs)\n";
        cout << " 2. MEDICAL    (Health/Injury)\n";
        cout << " 3. TACTICAL   (Military/Stealth)\n";
        cout << " 4. DANGER     (Hazards/Traps)\n";
        cout << " 5. EDUCATION  (Knowledge/Ideas)\n";
        cout << " 6. WEATHER    (Environment)\n";
        cout << " 7. TECH       (Network/System)\n";
        cout << " 8. EMOTION    (Social Status)\n";
        cout << " 9. SHOW ALL   (List Everything)\n";
        cout << " 0. BACK TO MENU\n";
        
        cout << "\nFILTER >>> ";
        int catChoice;
        if (!(cin >> catChoice)) { 
            cin.clear(); cin.ignore(1000, '\n');
            continue;
        }

        if(catChoice == 0) return;

        
        string filter = "";
        if(catChoice == 1) filter = "SURVIVAL";
        else if(catChoice == 2) filter = "MEDICAL";
        else if(catChoice == 3) filter = "TACTICAL";
        else if(catChoice == 4) filter = "DANGER";
        else if(catChoice == 5) filter = "EDUCATION";
        else if(catChoice == 6) filter = "WEATHER";
        else if(catChoice == 7) filter = "TECH";
        else if(catChoice == 8) filter = "EMOTION";
        
        clearScreen();
        cout << "\n[ SEARCHING DATABASE FOR: " << (filter == "" ? "ALL RECORDS" : filter) << " ]\n";
        cout << "------------------------------------------------\n";

        int count = 0;
        for(auto &s : db) {
            if(filter == "" || s.category == filter) {
                cout << " ID: [" << s.id << "] \t NAME: " << s.name << endl;
                count++;
            }
        }

        if(count == 0) cout << "\nNO DATA FOUND IN THIS SECTOR.\n";

        cout << "------------------------------------------------\n";
        cout << "Enter ID to Visualise (or 0 to go back): ";
        int choice; 
        cin >> choice;
        
        if(choice == 0) continue;
        
        bool found = false;
        for(auto &s : db) {
            if(s.id == choice) {
                clearScreen();
                typeWrite("\nDECODING GLYPH PATTERN...", 20);
                showSymbolCard(s);
                found = true;
                cout << "\nPress Enter to return...";
                cin.ignore(); cin.get();
            }
        }
        if(!found) {
            cout << "\nERROR: INVALID ID PROTOCOL!";
            sleepMs(1000);
        }
    }
}


void simulationMode() {
    int score = 0;
    clearScreen();
    typeWrite("\nINITIALIZING TRAINING MODULE...", 20);
    sleepMs(1000);

    
    clearScreen();
    cout << "\n[ MISSION 1: STEALTH ]\n";
    typeWrite("You are hiding in a bunker. Enemy footsteps heard outside.");
    typeWrite("Command your team to be QUIET using Glyph-Talk.");
    cout << "\nOptions: [301] ENEMY | [302] SILENCE | [101] WATER\n";
    cout << "COMMAND >>> ";
    int ans; cin >> ans;

    if(ans == 302) {
        typeWrite("\n>> CORRECT. Team is silent. Patrol passed by.", 20);
        
        showSymbolCard(db[4]); 
        score++;
    } else {
        typeWrite("\n>> FAILED. Noise detected. Mission compromised.", 20);
    }
    cout << "\nPress Enter..."; cin.ignore(); cin.get();

    
    clearScreen();
    cout << "\n[ MISSION 2: SURVIVAL ]\n";
    typeWrite("Your radio is broken. You have a severe leg injury.");
    typeWrite("A drone is scanning the area. Signal for MEDIC.");
    cout << "\nOptions: [201] CRITICAL | [102] SHELTER | [101] WATER\n";
    cout << "COMMAND >>> ";
    cin >> ans;

    if(ans == 201) {
        typeWrite("\n>> CORRECT. Drone recognized injury pattern.", 20);
       
        showSymbolCard(db[2]); 
        score++;
    } else {
        typeWrite("\n>> FAILED. Drone flew away.", 20);
    }

   
    clearScreen();
    cout << "\n--- TRAINING REPORT ---\n";
    cout << "SCORE: " << score << "/2\n";
    if(score == 2) cout << "RATING: EXPERT COMMUNICATOR\n";
    else cout << "RATING: NEEDS PRACTICE\n";
    
    cout << "\nPress Enter to return...";
    cin.ignore(); cin.get();
}



int main() {
    
    #ifdef _WIN32
        system("color 0A"); 
    #endif

    initDB();

    
    clearScreen();
    cout << "\n\n";
    cout << "\tGLYPH-TALK SECURE TERMINAL\n";
    cout << "\t--------------------------\n";
    string pass;
    cout << "\tENTER PASSCODE (Hint: 1234): ";
    cin >> pass;

    if(pass != "1234") {
        cout << "\n\tACCESS DENIED. SYSTEM LOCKING...";
        return 0;
    }

    loadingBar();

    
    while(true) {
        clearScreen();
        showLogo();
        cout << " [1] BROWSE PROTOCOLS (Full Database)\n";
        cout << " [2] TRAINING SIMULATION (Live Demo)\n";
        cout << " [3] ABOUT SYSTEM\n";
        cout << " [0] LOGOUT\n";
        cout << "\n SELECT OPERATION >>> ";
        
        int mainChoice;
        if (!(cin >> mainChoice)) { 
            cin.clear(); cin.ignore(1000, '\n'); 
            continue; 
        }

        if(mainChoice == 1) libraryMode();
        else if(mainChoice == 2) simulationMode();
        else if(mainChoice == 3) {
            clearScreen();
            showLogo();
            typeWrite("Project: Glyph-Talk (Visual Language Protocol)");
            typeWrite("Objective: Communication without words.");
            typeWrite("Developers: [Your Team Name]");
            cout << "\nPress Enter...";
            cin.ignore(); cin.get();
        }
        else if(mainChoice == 0) {
            typeWrite("\nSHUTTING DOWN...", 50);
            break;
        }
    }
    return 0;
}