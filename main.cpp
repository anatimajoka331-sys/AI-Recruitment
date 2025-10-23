 #include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <iomanip>

using namespace std;

// Helper: convert text to lowercase
string toLower(string text) {
    transform(text.begin(), text.end(), text.begin(), ::tolower);
    return text;
}

// Split string into words
vector<string> splitWords(string text) {
    vector<string> words;
    string word;
    stringstream ss(text);
    while (ss >> word) {
        words.push_back(toLower(word));
    }
    return words;
}

// Calculate skill match percentage
int calculateMatch(vector<string> jobSkills, vector<string> candidateSkills) {
    int matches = 0;
    for (string jobSkill : jobSkills) {
        for (string candSkill : candidateSkills) {
            if (jobSkill == candSkill) {
                matches++;
            }
        }
    }
    if (jobSkills.empty()) return 0;
    double percent = ((double)matches / jobSkills.size()) * 100;
    return (int)percent;
}

// Candidate structure
struct Candidate {
    string name;
    string skills;
    int matchScore;
};

// Main Program
int main() {
    cout << "==============================================\n";
    cout << "        AI Recruitment Matching System        \n";
    cout << "==============================================\n\n";

    string jobTitle, jobSkillsInput;
    cout << "Enter Job Title: ";
    getline(cin, jobTitle);

    cout << "Enter required skills for this job (separate with spaces): ";
    getline(cin, jobSkillsInput);
    vector<string> jobSkills = splitWords(jobSkillsInput);

    int numCandidates;
    cout << "\nHow many candidates do you want to add? ";
    cin >> numCandidates;
    cin.ignore(); // clear newline

    vector<Candidate> candidates(numCandidates);

    // Input candidate data
    for (int i = 0; i < numCandidates; i++) {
        cout << "\nCandidate " << i + 1 << " Name: ";
        getline(cin, candidates[i].name);

        cout << "Enter " << candidates[i].name << "'s skills (separate with spaces): ";
        getline(cin, candidates[i].skills);

        // Calculate match
        vector<string> candSkills = splitWords(candidates[i].skills);
        candidates[i].matchScore = calculateMatch(jobSkills, candSkills);
    }

    // Sort candidates by match score
    sort(candidates.begin(), candidates.end(), [](Candidate a, Candidate b) {
        return a.matchScore > b.matchScore;
    });

    cout << "\n==============================================\n";
    cout << "        Job Match Results for " << jobTitle << "\n";
    cout << "==============================================\n";

    cout << left << setw(20) << "Candidate" << setw(20) << "Match (%)" << "\n";
    cout << "----------------------------------------------\n";

    for (Candidate c : candidates) {
        cout << left << setw(20) << c.name << setw(20) << c.matchScore << "\n";
    }

    cout << "\nTop Candidate: " << candidates[0].name << " 🎯 (" << candidates[0].matchScore << "% match)\n";
    cout << "----------------------------------------------\n";
    cout << "Thank you for using the AI Recruitment System!\n";

    return 0;
}

