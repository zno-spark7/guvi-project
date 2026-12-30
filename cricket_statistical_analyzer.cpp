#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <limits>
using namespace std;

class Player {
private:
    int id, matches, innings, runs, highestScore, wickets;
    string name, team;
    double economyRate;

public:
    Player(int id, string name, string team, int matches, int innings,
           int runs, int highestScore, int wickets, double economyRate)
        : id(id), name(name), team(team), matches(matches), innings(innings),
          runs(runs), highestScore(highestScore), wickets(wickets),
          economyRate(economyRate) {}

    virtual ~Player() {}

    int getId() const { return id; }
    string getName() const { return name; }
    string getTeam() const { return team; }
    int getRuns() const { return runs; }
    int getWickets() const { return wickets; }

    double battingAverage() const {
        return innings > 0 ? static_cast<double>(runs) / innings : 0.0;
    }

    double strikeRate() const {
        // In this console project, strike rate is represented by runs/innings * 100.
        return innings > 0 ? (static_cast<double>(runs) / innings) * 100.0 : 0.0;
    }

    virtual void display() const {
        cout << "\nID: " << id
             << "\nName: " << name
             << "\nTeam: " << team
             << "\nMatches: " << matches
             << "\nInnings: " << innings
             << "\nRuns: " << runs
             << "\nHighest Score: " << highestScore
             << "\nBatting Average: " << fixed << setprecision(2) << battingAverage()
             << "\nStrike Rate: " << strikeRate()
             << "\nWickets: " << wickets
             << "\nEconomy Rate: " << economyRate << "\n";
    }

    void updateStats(int newMatches, int newInnings, int newRuns,
                     int newHighest, int newWickets, double newEconomy) {
        matches = newMatches;
        innings = newInnings;
        runs = newRuns;
        highestScore = newHighest;
        wickets = newWickets;
        economyRate = newEconomy;
    }
};

class Batsman : public Player {
public:
    using Player::Player;
    void display() const override {
        cout << "\n--- Batsman ---";
        Player::display();
    }
};

class Bowler : public Player {
public:
    using Player::Player;
    void display() const override {
        cout << "\n--- Bowler ---";
        Player::display();
    }
};

class Match {
private:
    int matchId;
    string team1, team2, result;
public:
    Match(int id, string t1, string t2, string r)
        : matchId(id), team1(t1), team2(t2), result(r) {}

    void display() const {
        cout << "\nMatch ID: " << matchId
             << "\nTeams: " << team1 << " vs " << team2
             << "\nResult: " << result << "\n";
    }
};

vector<Player*> players;
vector<Match> matches;

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

Player* findPlayer(int id) {
    for (Player* p : players)
        if (p->getId() == id) return p;
    return nullptr;
}

void addPlayer() {
    int id, m, i, r, hs, w;
    string name, team;
    double eco;

    cout << "\nEnter Player ID: ";
    cin >> id;
    if (findPlayer(id)) {
        cout << "Duplicate Player ID. Entry rejected.\n";
        return;
    }
    clearInput();
    cout << "Enter Player Name: "; getline(cin, name);
    cout << "Enter Team: "; getline(cin, team);
    cout << "Matches: "; cin >> m;
    cout << "Innings: "; cin >> i;
    cout << "Runs: "; cin >> r;
    cout << "Highest Score: "; cin >> hs;
    cout << "Wickets: "; cin >> w;
    cout << "Economy Rate: "; cin >> eco;

    players.push_back(new Player(id, name, team, m, i, r, hs, w, eco));
    cout << "Player added successfully.\n";
}

void displayPlayers() {
    if (players.empty()) {
        cout << "No player records available.\n";
        return;
    }
    for (Player* p : players) p->display();
}

void searchPlayer() {
    int id;
    cout << "Enter Player ID: ";
    cin >> id;
    Player* p = findPlayer(id);
    if (p) p->display();
    else cout << "Player not found.\n";
}

void updatePlayer() {
    int id;
    cout << "Enter Player ID: ";
    cin >> id;
    Player* p = findPlayer(id);
    if (!p) {
        cout << "Player not found.\n";
        return;
    }
    int m, i, r, hs, w;
    double eco;
    cout << "New Matches: "; cin >> m;
    cout << "New Innings: "; cin >> i;
    cout << "New Runs: "; cin >> r;
    cout << "New Highest Score: "; cin >> hs;
    cout << "New Wickets: "; cin >> w;
    cout << "New Economy Rate: "; cin >> eco;
    p->updateStats(m, i, r, hs, w, eco);
    cout << "Statistics updated successfully.\n";
}

void deletePlayer() {
    int id;
    cout << "Enter Player ID: ";
    cin >> id;
    for (size_t i = 0; i < players.size(); ++i) {
        if (players[i]->getId() == id) {
            delete players[i];
            players.erase(players.begin() + i);
            cout << "Player deleted successfully.\n";
            return;
        }
    }
    cout << "Player not found.\n";
}

void addMatch() {
    int id;
    string t1, t2, result;
    cout << "Enter Match ID: "; cin >> id;
    clearInput();
    cout << "Team 1: "; getline(cin, t1);
    cout << "Team 2: "; getline(cin, t2);
    cout << "Result: "; getline(cin, result);
    matches.emplace_back(id, t1, t2, result);
    cout << "Match added successfully.\n";
}

void displayMatches() {
    if (matches.empty()) {
        cout << "No match records available.\n";
        return;
    }
    for (const Match& m : matches) m.display();
}

void performanceAnalysis() {
    if (players.empty()) {
        cout << "No player records available.\n";
        return;
    }
    Player* topRuns = players[0];
    Player* topWickets = players[0];
    for (Player* p : players) {
        if (p->getRuns() > topRuns->getRuns()) topRuns = p;
        if (p->getWickets() > topWickets->getWickets()) topWickets = p;
    }
    cout << "\n=== PERFORMANCE ANALYSIS ===\n";
    cout << "Top Run Scorer: " << topRuns->getName()
         << " (" << topRuns->getRuns() << " runs)\n";
    cout << "Top Wicket Taker: " << topWickets->getName()
         << " (" << topWickets->getWickets() << " wickets)\n";
}

void teamStatistics() {
    if (players.empty()) {
        cout << "No player records available.\n";
        return;
    }
    string team;
    clearInput();
    cout << "Enter Team: "; getline(cin, team);
    int count = 0, totalRuns = 0, totalWickets = 0;
    for (Player* p : players) {
        if (p->getTeam() == team) {
            count++;
            totalRuns += p->getRuns();
            totalWickets += p->getWickets();
        }
    }
    if (count == 0) {
        cout << "Team not found.\n";
        return;
    }
    cout << "\nTeam: " << team
         << "\nPlayers: " << count
         << "\nTotal Runs: " << totalRuns
         << "\nTotal Wickets: " << totalWickets << "\n";
}

void summary() {
    int totalRuns = 0, totalWickets = 0;
    for (Player* p : players) {
        totalRuns += p->getRuns();
        totalWickets += p->getWickets();
    }
    cout << "\n=== CRICKET SUMMARY ===\n";
    cout << "Total Players: " << players.size() << "\n";
    cout << "Total Matches: " << matches.size() << "\n";
    cout << "Total Runs in Records: " << totalRuns << "\n";
    cout << "Total Wickets in Records: " << totalWickets << "\n";
}

int main() {
    int choice;
    do {
        cout << "\n========================================\n";
        cout << "       CRICKET STATISTICAL ANALYZER\n";
        cout << "========================================\n";
        cout << "1. Add Player\n2. Display Players\n3. Search Player\n";
        cout << "4. Update Player Statistics\n5. Delete Player\n";
        cout << "6. Add Match\n7. Display Match Statistics\n";
        cout << "8. Player Performance Analysis\n9. Team Statistics\n";
        cout << "10. Cricket Summary\n0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addPlayer(); break;
            case 2: displayPlayers(); break;
            case 3: searchPlayer(); break;
            case 4: updatePlayer(); break;
            case 5: deletePlayer(); break;
            case 6: addMatch(); break;
            case 7: displayMatches(); break;
            case 8: performanceAnalysis(); break;
            case 9: teamStatistics(); break;
            case 10: summary(); break;
            case 0: cout << "Thank you for using Cricket Statistical Analyzer.\n"; break;
            default: cout << "Invalid menu choice.\n";
        }
    } while (choice != 0);

    for (Player* p : players) delete p;
    return 0;
}
