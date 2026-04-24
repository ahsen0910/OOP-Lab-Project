#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int MaxCanditates = 20;
const int MaxVoters = 50;

class Candidate {
private:
    string name;
    int votes;

public:
    Candidate() {
        name = "";
        votes = 0;
    }

    Candidate(string n, int v) {
        name = n;
        votes = v;
    }

    void setName(string n) {
        name = n;
    }

    void setVotes(int v) {
        votes = v;
    }

    string getName() {
        return name;
    }

    int getVotes() {
        return votes;
    }

    void addVote() {
        votes++;
    }
};

class Voter {
private:
    string username;
    string password;
    int hasVoted;

public:
    Voter() {
        username = "";
        password = "";
        hasVoted = 0;
    }

    Voter(string u, string p, int v) {
        username = u;
        password = p;
        hasVoted = v;
    }

    void setUsername(string u) {
        username = u;
    }

    void setPassword(string p) {
        password = p;
    }

    void setHasVoted(int v) {
        hasVoted = v;
    }

    string getUsername() {
        return username;
    }

    string getPassword() {
        return password;
    }

    int getHasVoted() {
        return hasVoted;
    }
};

class ElectionSystem {
private:
    Candidate candidates[MaxCanditates];
    Voter voters[MaxVotes];
    int candidateCount;
    int voterCount;

public:
    ElectionSystem() {
        candidateCount = 0;
        voterCount = 0;
    }

    void loadCandidates() {
        ifstream fin("candidates.txt");

        if (fin.is_open() == false) {
            ofstream fout("candidates.txt");
            fout << "Amber\n";
            fout << "Ahsen\n";
            fout << "Faiqa\n";
            fout.close();

            fin.open("candidates.txt");
        }

        candidateCount = 0;
        string name;
        int votes;

        while (fin >> name >> votes && candidateCount < MaxCanditates) {
            candidates[candidateCount].setName(name);
            candidates[candidateCount].setVotes(votes);
            candidateCount++;
        }

        fin.close();
    }

    void saveCandidates() {
        ofstream fout("candidates.txt");

        for (int i = 0; i < candidateCount; i++) {
            fout << candidates[i].getName() << " "
                 << candidates[i].getVotes() << "\n";
        }

        fout.close();
    }

    void loadVoters() {
        ifstream fin("voters.txt");

        if (fin.is_open() == false) {
            ofstream fout("voters.txt");
            fout << "Hassaan 0616\n";
            fout << "Muaviah 0864\n";
            fout << "Husnain 0765\n";
            fout.close();

            fin.open("voters.txt");
        }

        voterCount = 0;
        string username, password;
        int voted;

        while (fin >> username >> password >> voted && voterCount < MAX_VOTERS) {
            voters[voterCount] = Voter(username, password, voted);
            voterCount++;
        }

        fin.close();
    }

    void saveVoters() {
        ofstream fout("voters.txt");

        for (int i = 0; i < voterCount; i++) {
            fout << voters[i].getUsername() << " "
                 << voters[i].getPassword() << " "
                 << voters[i].getHasVoted() << "\n";
        }

        fout.close();
    }

    int login() {
        string inputUsername, inputPassword;

        cout << "\nVoter Login\n";
        cout << "Username: ";
        cin >> inputUsername;
        cout << "Password: ";
        cin >> inputPassword;

        for (int i = 0; i < voterCount; i++) {
            if (voters[i].getUsername() == inputUsername &&
                voters[i].getPassword() == inputPassword) {
                cout << "\nLogin successful.\n";
                return i;
            }
        }

        cout << "\nInvalid username or password.\n";
        return -1;
    }

    bool usernameExists(string username) {
        for (int i = 0; i < voterCount; i++) {
            if (voters[i].getUsername() == username) {
                return true;
            }
        }
        return false;
    }

    void registerVoter() {
        if (voterCount >= MaxVoters) {
            cout << "\nVoter list is full.\n";
            return;
        }

        string newUsername, newPassword;

        cout << "\nRegister New Voter\n";
        cout << "Enter username: ";
        cin >> newUsername;

        if (usernameExists(newUsername)) {
            cout << "Username already exists.\n";
            return;
        }

        cout << "Enter password: ";
        cin >> newPassword;

        voters[voterCount] = Voter(newUsername, newPassword, 0);
        voterCount++;

        saveVoters();

        cout << "\nRegistration successful.\n";
    }

    bool vote(int voterIndex) {
        int choice;

        cout << "\nCandidates\n";
        for (int i = 0; i < candidateCount; i++) {
            cout << i + 1 << ". " << candidates[i].getName() << endl;
        }

        cout << "Enter your vote: ";
        cin >> choice;

        if (choice >= 1 && choice <= candidateCount) {
            candidates[choice - 1].addVote();
            voters[voterIndex].setHasVoted(1);

            saveCandidates();
            saveVoters();

            cout << "\nVote recorded for " << candidates[choice - 1].getName() << ".\n";
            return true;
        } else {
            cout << "\nInvalid selection.\n";
            return false;
        }
    }

    void displayResults() {
        cout << "\nElection Results\n";

        if (candidateCount == 0) {
            cout << "No candidates found.\n";
            return;
        }

        int maxVotes = candidates[0].getVotes();
        int leadingIndex = 0;

        for (int i = 0; i < candidateCount; i++) {
            cout << candidates[i].getName() << " : " << candidates[i].getVotes() << " votes\n";

            if (candidates[i].getVotes() > maxVotes) {
                maxVotes = candidates[i].getVotes();
                leadingIndex = i;
            }
        }

        cout << "\nLeading Candidate: " << candidates[leadingIndex].getName() << endl;
    }

    void run() {
        loadCandidates();
        loadVoters();

        int choice;

        do {
            cout << "Online Election System\n";
            cout << "1. Login and Vote\n";
            cout << "2. Register as New Voter\n";
            cout << "3. View Election Results\n";
            cout << "4. Exit\n";
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
                case 1: {
                    int index = login();
                    if (index != -1) {
                        if (voters[index].getHasVoted() == 1) {
                            cout << "You have already voted.\n";
                        } else {
                            vote(index);
                        }
                    }
                    break;
                }

                case 2:
                    registerVoter();
                    break;

                case 3:
                    displayResults();
                    break;

                case 4:
                    cout << "\nThank you for your vote.\n";
                    break;

                default:
                    cout << "\nInvalid choice.\n";
            }
        } while (choice != 4);
    }
};

int main() {
    ElectionSystem system;
    system.run();
    return 0;
}
