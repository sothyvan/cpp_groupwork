#include <iostream>
#include <string>
#include "tree.hpp"

using namespace std;

int main() {
    TournamentBracket bracket;
    
    // Example from the assignment
    string players[] = {"Ah Poy", "Sambath", "Vathana", "Van", "Pich", "Cheat", "Rith", "Bot"};
    int numPlayers = 8;
    
    // 1. Build bracket
    cout << "1. BUILDING BRACKET\n";
    bracket.buildBracket(players, numPlayers);
    bracket.printBracket();
    
    // 2. Round 1 results
    cout << "2. ROUND 1 RESULTS\n";
    bracket.recordResult("M1", "Ah Poy");
    bracket.recordResult("M2", "Vathana");
    bracket.recordResult("M3", "Cheat");
    bracket.recordResult("M4", "Bot");
    bracket.printBracket();
    
    // 3. Round 2 results (Semifinals)
    cout << "3. ROUND 2 RESULTS (Semifinals)\n";
    bracket.recordResult("M5", "Ah Poy");
    bracket.recordResult("M6", "Bot");
    bracket.printBracket();
    
    // 4. Final result
    cout << "4. FINAL RESULT\n";
    bracket.recordResult("M7", "Ah Poy");
    bracket.printBracket();
    
    // 5. Meeting queries
    cout << "5. MEETING QUERIES\n";
    bracket.wouldMeet("Vathana", "Bot");
    bracket.wouldMeet("Ah Poy", "Van");
    
    // 6. Path to final queries
    cout << "\n6. PATH TO FINAL QUERIES\n";
    bracket.pathToFinal("Ah Poy");
    bracket.pathToFinal("Cheat");
    
    return 0;
}