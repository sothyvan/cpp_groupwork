#include <iostream>
#include <string>
#include "tree.hpp"

using namespace std;

int main() {
    TournamentBracket bracket;
    
    // Example from the assignment
    string players[] = {"Anna", "Ben", "Chou", "Dara", "Ean", "Faye", "Gita", "Hout"};
    int numPlayers = 8;
    
    // 1. Build bracket
    cout << "1. BUILDING BRACKET\n";
    bracket.buildBracket(players, numPlayers);
    bracket.printBracket();
    
    // 2. Round 1 results
    cout << "2. ROUND 1 RESULTS\n";
    bracket.recordResult("M1", "Anna");
    bracket.recordResult("M2", "Chou");
    bracket.recordResult("M3", "Faye");
    bracket.recordResult("M4", "Hout");
    bracket.printBracket();
    
    // 3. Round 2 results (Semifinals)
    cout << "3. ROUND 2 RESULTS (Semifinals)\n";
    bracket.recordResult("M5", "Anna");
    bracket.recordResult("M6", "Hout");
    bracket.printBracket();
    
    // 4. Final result
    cout << "4. FINAL RESULT\n";
    bracket.recordResult("M7", "Anna");
    bracket.printBracket();
    
    // 5. Meeting queries
    cout << "5. MEETING QUERIES\n";
    bracket.wouldMeet("Chou", "Hout");
    bracket.wouldMeet("Anna", "Dara");
    
    // 6. Path to final queries
    cout << "\n6. PATH TO FINAL QUERIES\n";
    bracket.pathToFinal("Anna");
    bracket.pathToFinal("Faye");
    
    return 0;
}