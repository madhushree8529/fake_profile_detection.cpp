#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

// ================= PROFILE CLASS =================
class Profile {
public:
    int followers, following, posts, accountAge;
    bool hasProfilePic, hasBio;

    void input() {
        cout << "\nEnter Followers: ";
        cin >> followers;

        cout << "Enter Following: ";
        cin >> following;

        cout << "Enter Posts: ";
        cin >> posts;

        cout << "Enter Account Age (days): ";
        cin >> accountAge;

        cout << "Has Profile Picture? (1/0): ";
        cin >> hasProfilePic;

        cout << "Has Bio? (1/0): ";
        cin >> hasBio;
    }

    void display() {
        cout << "\nFollowers: " << followers;
        cout << "\nFollowing: " << following;
        cout << "\nPosts: " << posts;
        cout << "\nAccount Age: " << accountAge;
        cout << "\nProfile Pic: " << (hasProfilePic ? "Yes" : "No");
        cout << "\nBio: " << (hasBio ? "Yes" : "No") << endl;
    }
};

// ================= DETECTOR CLASS =================
class FakeProfileDetector {
public:
    int predict(Profile p, int &score) {
        score = 0;

        if (!p.hasProfilePic) score += 2;
        if (!p.hasBio) score += 1;
        if (p.accountAge < 30) score += 2;

        if (p.followers == 0 || p.following > p.followers * 5)
            score += 2;

        if (p.posts == 0 || p.posts > 1000)
            score += 1;

        return (score >= 5) ? 1 : 0;
    }

    void showResult(Profile p) {
        int score;
        int result = predict(p, score);

        cout << "\n===== ANALYSIS =====\n";
        p.display();

        cout << "\nScore: " << score << "/8\n";

        if (result == 1)
            cout << "?? RESULT: FAKE PROFILE\n";
        else
            cout << "? RESULT: GENUINE PROFILE\n";
    }
};

// ================= FILE SAVE =================
void saveToFile(Profile p, int result) {
    ofstream file("results.txt", ios::app);

    file << p.followers << " "
         << p.following << " "
         << p.posts << " "
         << p.accountAge << " "
         << p.hasProfilePic << " "
         << p.hasBio << " "
         << result << endl;

    file.close();
}

// ================= MENU =================
void menu() {
    cout << "\n===== MENU =====\n";
    cout << "1. Test Single Profile\n";
    cout << "2. Test Multiple Profiles\n";
    cout << "3. Exit\n";
    cout << "Enter choice: ";
}

// ================= MAIN =================
int main() {
    FakeProfileDetector detector;
    int choice;

    cout << "==== FAKE PROFILE DETECTION SYSTEM ====\n";

    while (true) {
        menu();
        cin >> choice;

        if (choice == 1) {
            Profile p;
            p.input();

            int score;
            int result = detector.predict(p, score);

            detector.showResult(p);
            saveToFile(p, result);

        } 
        else if (choice == 2) {
            int n;
            cout << "Enter number of profiles: ";
            cin >> n;

            vector<Profile> profiles(n);

            for (int i = 0; i < n; i++) {
                cout << "\n--- Profile " << i + 1 << " ---\n";
                profiles[i].input();
            }

            for (int i = 0; i < n; i++) {
                int score;
                int result = detector.predict(profiles[i], score);

                cout << "\n### Profile " << i + 1 << " Result ###\n";
                detector.showResult(profiles[i]);
                saveToFile(profiles[i], result);
            }

        } 
        else if (choice == 3) {
            cout << "Exiting...\n";
            break;
        } 
        else {
            cout << "Invalid choice!\n";
        }
    }

    return 0;
}
