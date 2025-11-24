#include <iostream>
#include <string>
#include <queue>
#ifndef tree_hpp
#define tree_hpp

using namespace std;

struct TreeNode {
    string matchId;
    string leftParticipant;
    string rightParticipant;
    string winner;
    TreeNode* left;
    TreeNode* right;
    TreeNode* parent;
    int round;
    
    TreeNode(string id = "") : matchId(id), leftParticipant("?"), rightParticipant("?"), 
                              winner("?"), left(nullptr), right(nullptr), parent(nullptr), round(0) {}
};

class TournamentBracket {
private:
    TreeNode* root;
    int totalMatches;
    int totalRounds;
    
    // Helper function to calculate total rounds
    int calculateTotalRounds(int numPlayers) {
        int rounds = 0;
        int players = numPlayers;
        while (players > 1) {
            rounds++;
            players /= 2;
        }
        return rounds;
    }
    
    // Pad to next power of 2
    int nextPowerOf2(int n) {
        int power = 1;
        while (power < n) {
            power *= 2;
        }
        return power;
    }
    
    // Build bracket - bottom up approach
    void buildBracketBottomUp(string players[], int numPlayers) {
        int paddedSize = nextPowerOf2(numPlayers);
        totalRounds = calculateTotalRounds(paddedSize);
        
        // Create all leaf nodes (Round 1 matches)
        queue<TreeNode*> currentLevel;
        int matchCounter = 1;
        
        for (int i = 0; i < paddedSize; i += 2) {
            TreeNode* match = new TreeNode("M" + to_string(matchCounter++));
            match->round = 1;
            
            // Assign left participant
            if (i < numPlayers) {
                match->leftParticipant = players[i];
            } else {
                match->leftParticipant = "BYE";
            }
            
            // Assign right participant
            if (i + 1 < numPlayers) {
                match->rightParticipant = players[i + 1];
            } else {
                match->rightParticipant = "BYE";
            }
            
            // Auto-advance if one side is BYE
            if (match->leftParticipant == "BYE" && match->rightParticipant != "BYE") {
                match->winner = match->rightParticipant;
            } else if (match->rightParticipant == "BYE" && match->leftParticipant != "BYE") {
                match->winner = match->leftParticipant;
            }
            
            currentLevel.push(match);
        }
        
        // Build upper rounds
        int currentRound = 2;
        while (currentLevel.size() > 1) {
            queue<TreeNode*> nextLevel;
            
            while (!currentLevel.empty()) {
                TreeNode* left = currentLevel.front();
                currentLevel.pop();
                TreeNode* right = currentLevel.front();
                currentLevel.pop();
                
                TreeNode* parent = new TreeNode("M" + to_string(matchCounter++));
                parent->round = currentRound;
                parent->left = left;
                parent->right = right;
                left->parent = parent;
                right->parent = parent;
                
                // Set participants based on children's winners
                if (left->winner != "?") {
                    parent->leftParticipant = left->winner;
                } else {
                    parent->leftParticipant = "?";
                }
                
                if (right->winner != "?") {
                    parent->rightParticipant = right->winner;
                } else {
                    parent->rightParticipant = "?";
                }
                
                nextLevel.push(parent);
            }
            
            currentLevel = nextLevel;
            currentRound++;
        }
        
        root = currentLevel.front();
        totalMatches = matchCounter - 1;
    }
    
    TreeNode* findMatch(TreeNode* node, const string& matchId) {
        if (!node) return nullptr;
        if (node->matchId == matchId) return node;
        
        TreeNode* left = findMatch(node->left, matchId);
        if (left) return left;
        
        return findMatch(node->right, matchId);
    }
    
    TreeNode* findPlayer(TreeNode* node, const string& player) {
        if (!node) return nullptr;
        
        // Check if this is a leaf node containing the player
        if (!node->left && !node->right) {
            if (node->leftParticipant == player || node->rightParticipant == player) {
                return node;
            }
        }
        
        TreeNode* left = findPlayer(node->left, player);
        if (left) return left;
        
        return findPlayer(node->right, player);
    }
    
    void printRound(TreeNode* node, int targetRound) {
        if (!node) return;
        
        if (node->round == targetRound) {
            cout << node->matchId << ": " << node->leftParticipant 
                 << " vs " << node->rightParticipant 
                 << " -> Winner: " << (node->winner != "?" ? node->winner : "?") << endl;
        }
        
        printRound(node->left, targetRound);
        printRound(node->right, targetRound);
    }

public:
    TournamentBracket() : root(nullptr), totalMatches(0), totalRounds(0) {}
    
    void buildBracket(string players[], int n) {
        cout << "Building bracket for " << n << " players..." << endl;
        buildBracketBottomUp(players, n);
        
        cout << "Bracket built successfully!" << endl;
        cout << "Total rounds: " << totalRounds << endl;
        cout << "Total matches: " << totalMatches << endl << endl;
    }
    
    bool recordResult(const string& matchId, const string& winnerName) {
        TreeNode* match = findMatch(root, matchId);
        if (!match) {
            cout << "Error: Match " << matchId << " not found!" << endl;
            return false;
        }
        
        // Check if match already decided
        if (match->winner != "?") {
            cout << "Error: Match " << matchId << " already decided! Winner: " << match->winner << endl;
            return false;
        }
        
        // Validate both participants are known
        if (match->leftParticipant == "?" || match->rightParticipant == "?") {
            cout << "Error: Cannot record result for " << matchId << " - both participants must be known!" << endl;
            cout << "Current participants: " << match->leftParticipant << " vs " << match->rightParticipant << endl;
            return false;
        }
        
        // Validate winner is one of the participants
        if (match->leftParticipant != winnerName && match->rightParticipant != winnerName) {
            cout << "Error: " << winnerName << " is not a participant in match " << matchId << endl;
            cout << "Participants: " << match->leftParticipant << " vs " << match->rightParticipant << endl;
            return false;
        }
        
        // Record the winner
        match->winner = winnerName;
        
        // Propagate to parent
        if (match->parent) {
            if (match->parent->left == match) {
                match->parent->leftParticipant = winnerName;
            } else {
                match->parent->rightParticipant = winnerName;
            }
        }
        
        cout << "Recorded: " << winnerName << " wins " << matchId << endl;
        return true;
    }
    
    void printBracket() {
        cout << "\n=== CURRENT BRACKET ===" << endl;
        
        if (!root) {
            cout << "Bracket not built yet!" << endl;
            return;
        }
        
        // Print each round from 1 to final round
        for (int round = 1; round <= totalRounds; round++) {
            cout << "\n--- Round " << round;
            if (round == totalRounds) cout << " (FINAL)";
            else if (round == totalRounds - 1) cout << " (SEMIFINALS)";
            cout << " ---" << endl;
            printRound(root, round);
        }
        cout << "\n======================" << endl << endl;
    }
    
    void pathToFinal(const string& player) {
        TreeNode* playerNode = findPlayer(root, player);
        if (!playerNode) {
            cout << "Error: Player " << player << " not found!" << endl;
            return;
        }
        
        cout << "Path to final for " << player << ": ";
        
        TreeNode* current = playerNode;
        string path = "";
        bool lost = false;
        
        while (current) {
            if (!path.empty()) path = " <- " + path;
            path = current->matchId + path;
            
            // Check if player lost this match (stop at first loss policy)
            if (current->winner != "?" && current->winner != player) {
                lost = true;
                cout << path << " (Lost in " << current->matchId << ")" << endl;
                return;
            }
            
            current = current->parent;
        }
        
        cout << path;
        if (!lost && playerNode->winner == player) {
            cout << " (Champion!)";
        } else if (!lost) {
            cout << " (Theoretical path)";
        }
        cout << endl;
    }
    
    void wouldMeet(const string& p1, const string& p2) {
        TreeNode* node1 = findPlayer(root, p1);
        TreeNode* node2 = findPlayer(root, p2);
        
        if (!node1 || !node2) {
            cout << "Error: One or both players not found!" << endl;
            return;
        }
        
        // Check if they're in the same first match
        if (node1 == node2) {
            cout << p1 << " and " << p2 << " meet in " << node1->matchId 
                 << " (Round " << node1->round << ")" << endl;
            return;
        }
        
        // Find common ancestor (LCA)
        TreeNode* temp1 = node1;
        TreeNode* temp2 = node2;
        
        // Move to same level
        while (temp1 && temp1->round < temp2->round) temp2 = temp2->parent;
        while (temp2 && temp2->round < temp1->round) temp1 = temp1->parent;
        
        // Find common ancestor
        while (temp1 != temp2 && temp1 && temp2) {
            temp1 = temp1->parent;
            temp2 = temp2->parent;
        }
        
        if (temp1) {
            cout << p1 << " and " << p2 << " would meet in " << temp1->matchId 
                 << " (Round " << temp1->round << ")" << endl;
        } else {
            cout << p1 << " and " << p2 << " would not meet!" << endl;
        }
    }
};

#endif