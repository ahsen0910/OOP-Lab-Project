
#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>

using namespace std;

const int MaxCandidates = 20;
const int MaxVoters = 50;

inline bool IsValidChoice(int Choice, int CandidateCount) {
    return Choice >= 1 && Choice <= CandidateCount;
}

class Candidate;
ostream& operator<<(ostream& Output, const Candidate& CandidateObj);

class Person {
protected:
    string Name;

public:
    Person() : Name("") {}
    Person(const string& NameValue) : Name(NameValue) {}

    void setName(const string& NameValue) {
        this->Name = NameValue;
    }

    string getName() const {
        return Name;
    }

    virtual void show() const = 0;
    virtual ~Person() {}
};

class AuditInfo {
protected:
    string CreatedBy;

public:
    AuditInfo() : CreatedBy("System") {}

    string getCreatedBy() const {
        return CreatedBy;
    }
};

class Candidate : public Person, public AuditInfo {
private:
    int Votes;

public:
    Candidate() : Person(), AuditInfo(), Votes(0) {}
    Candidate(const string& NameValue, int VotesValue) : Person(NameValue), AuditInfo(), Votes(VotesValue) {}

    void setVotes(int VotesValue) {
        this->Votes = VotesValue;
    }

    int getVotes() const {
        return Votes;
    }

    void addVote() {
        Votes++;
    }

    void show() const override {
        cout << Name << " : " << Votes << " votes";
    }

    friend ostream& operator<<(ostream& Output, const Candidate& CandidateObj);
};

ostream& operator<<(ostream& Output, const Candidate& CandidateObj) {
    Output << CandidateObj.Name << " : " << CandidateObj.Votes << " votes";
    return Output;
}

class Voter : public Person, public AuditInfo {
private:
    string Password;
    int HasVoted;

public:
    Voter() : Person(), AuditInfo(), Password(""), HasVoted(0) {}
    Voter(const string& UsernameValue, const string& PasswordValue, int VotedValue)
        : Person(UsernameValue), AuditInfo(), Password(PasswordValue), HasVoted(VotedValue) {}

    void setPassword(const string& PasswordValue) {
        this->Password = PasswordValue;
    }

    void setHasVoted(int VotedValue) {
        this->HasVoted = VotedValue;
    }

    string getPassword() const {
        return Password;
    }

    int getHasVoted() const {
        return HasVoted;
    }

    void show() const override {
        cout << Name << " (hasVoted = " << HasVoted << ")";
    }
};

class ElectionSystem {
private:
    Candidate Candidates[MaxCandidates];
    Voter Voters[MaxVoters];
    int CandidateCount;
    int VoterCount;

    static int TotalVotesCast;

    void createDefaultCandidatesFile() {
        ofstream fout("candidates.txt");
        if (!fout) {
            throw runtime_error("Unable to create candidates.txt");
        }

        fout << "Amber 0\n";
        fout << "Ahsen 0\n";
        fout << "Faiqa 0\n";
    }

    void createDefaultVotersFile() {
        ofstream fout("voters.txt");
        if (!fout) {
            throw runtime_error("Unable to create voters.txt");
        }

        fout << "Hassaan 0616 0\n";
        fout << "Muaviah 0864 0\n";
        fout << "Husnain 0765 0\n";
    }

    void showPerson(const Person& P) const {
        P.show();
    }

public:
    ElectionSystem() : CandidateCount(0), VoterCount(0) {}

    static int getTotalVotesCast() {
        return TotalVotesCast;
    }

    void loadCandidates() {
        ifstream fin("candidates.txt");

        if (!fin.is_open() || fin.peek() == ifstream::traits_type::eof()) {
            if (fin.is_open()) {
                fin.close();
            }
            createDefaultCandidatesFile();
            fin.open("candidates.txt");
        }

        if (!fin.is_open()) {
            throw runtime_error("Could not open candidates.txt");
        }

        CandidateCount = 0;
        string NameValue;
        int VotesValue;

        while (fin >> NameValue >> VotesValue && CandidateCount < MaxCandidates) {
            Candidates[CandidateCount].setName(NameValue);
            Candidates[CandidateCount].setVotes(VotesValue);
            CandidateCount++;
        }

        fin.close();

        if (CandidateCount == 0) {
            throw runtime_error("No valid candidates found in candidates.txt");
        }
    }

    void saveCandidates() {
        ofstream fout("candidates.txt");
        if (!fout) {
            throw runtime_error("Could not save candidates.txt");
        }

        for (int Index = 0; Index < CandidateCount; Index++) {
            fout << Candidates[Index].getName() << " "
                 << Candidates[Index].getVotes() << "\n";
        }
    }

    void loadVoters() {
        ifstream fin("voters.txt");

        if (!fin.is_open() || fin.peek() == ifstream::traits_type::eof()) {
            if (fin.is_open()) {
                fin.close();
            }
            createDefaultVotersFile();
            fin.open("voters.txt");
        }

        if (!fin.is_open()) {
            throw runtime_error("Could not open voters.txt");
        }

        VoterCount = 0;
        string UsernameValue, PasswordValue;
        int VotedValue;

        while (fin >> UsernameValue >> PasswordValue >> VotedValue && VoterCount < MaxVoters) {
            Voters[VoterCount] = Voter(UsernameValue, PasswordValue, VotedValue);
            VoterCount++;
        }

        fin.close();

        if (VoterCount == 0) {
            throw runtime_error("No valid voters found in voters.txt");
        }
    }

    void saveVoters() {
        ofstream fout("voters.txt");
        if (!fout) {
            throw runtime_error("Could not save voters.txt");
        }

        for (int Index = 0; Index < VoterCount; Index++) {
            fout << Voters[Index].getName() << " "
                 << Voters[Index].getPassword() << " "
                 << Voters[Index].getHasVoted() << "\n";
        }
    }

    bool usernameExists(const string& UsernameValue) const {
        for (int Index = 0; Index < VoterCount; Index++) {
            if (Voters[Index].getName() == UsernameValue) {
                return true;
            }
        }
        return false;
    }

    int login() const {
        string InputUsername, InputPassword;

        cout << "\nVoter Login\n";
        cout << "Username: ";
        cin >> InputUsername;
        cout << "Password: ";
        cin >> InputPassword;

        for (int Index = 0; Index < VoterCount; Index++) {
            if (Voters[Index].getName() == InputUsername &&
                Voters[Index].getPassword() == InputPassword) {
                cout << "\nLogin successful.\n";
                return Index;
            }
        }

        cout << "\nInvalid username or password.\n";
        return -1;
    }

    void registerVoter() {
        if (VoterCount >= MaxVoters) {
            cout << "\nVoter list is full.\n";
            return;
        }

        string NewUsername, NewPassword;

        cout << "\nRegister New Voter\n";
        cout << "Enter username: ";
        cin >> NewUsername;

        if (usernameExists(NewUsername)) {
            cout << "Username already exists.\n";
            return;
        }

        cout << "Enter password: ";
        cin >> NewPassword;

        Voters[VoterCount] = Voter(NewUsername, NewPassword, 0);
        VoterCount++;

        saveVoters();
        cout << "\nRegistration successful.\n";
    }

    bool vote(int VoterIndex) {
        try {
            if (CandidateCount == 0) {
                throw runtime_error("No candidates available.");
            }

            int Choice;

            cout << "\nCandidates\n";
            for (int Index = 0; Index < CandidateCount; Index++) {
                cout << Index + 1 << ". " << Candidates[Index] << "\n";
            }

            cout << "Enter your vote: ";
            cin >> Choice;

            if (!cin) {
                throw runtime_error("Invalid input for vote choice.");
            }

            if (!IsValidChoice(Choice, CandidateCount)) {
                throw out_of_range("Invalid selection.");
            }

            Candidates[Choice - 1].addVote();
            Voters[VoterIndex].setHasVoted(1);
            TotalVotesCast++;

            saveCandidates();
            saveVoters();

            cout << "\nVote recorded for " << Candidates[Choice - 1].getName() << ".\n";
            return true;
        }
        catch (const exception& E) {
            cout << "\nError: " << E.what() << "\n";
            return false;
        }
    }

    void displayResults() const {
        cout << "\nElection Results\n";

        if (CandidateCount == 0) {
            cout << "No candidates found.\n";
            return;
        }

        int MaxVotes = Candidates[0].getVotes();
        int LeadingIndex = 0;

        for (int Index = 0; Index < CandidateCount; Index++) {
            cout << Candidates[Index] << "\n";

            if (Candidates[Index].getVotes() > MaxVotes) {
                MaxVotes = Candidates[Index].getVotes();
                LeadingIndex = Index;
            }
        }

        cout << "\nLeading Candidate: " << Candidates[LeadingIndex].getName() << endl;
        cout << "Total Votes Cast: " << TotalVotesCast << endl;
    }

    void run() {
        try {
            loadCandidates();
            loadVoters();
        }
        catch (const exception& E) {
            cout << "Startup error: " << E.what() << endl;
            return;
        }

        int Choice;

        do {
            cout << "\nOnline Election System\n";
            cout << "1. Login and Vote\n";
            cout << "2. Register as New Voter\n";
            cout << "3. View Election Results\n";
            cout << "4. Exit\n";
            cout << "Enter your choice: ";
            cin >> Choice;

            switch (Choice) {
                case 1: {
                    int Index = login();
                    if (Index != -1) {
                        if (Voters[Index].getHasVoted() == 1) {
                            cout << "You have already voted.\n";
                        }
                        else {
                            vote(Index);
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
                    cout << "Thank you for your vote.\n";
                    break;

                default:
                    cout << "Invalid choice.\n";
            }
        } while (Choice != 4);
    }
};

int ElectionSystem::TotalVotesCast = 0;

int main() {
    ElectionSystem System;
    System.run();
    return 0;
}
