#include <iostream>
    #include <string>
    #include <cmath>
    #include <iomanip>
    using namespace std;

    struct Claim {
        string amount;
        string previous;
        string documents;
        string delay;
        string match;
        string label;
    };

    // Synthetic classroom examples only.
    // G = genuine, S = suspicious.
    const Claim training[] = {
        {"LOW","NO","COMPLETE","SHORT","MATCH","G"},
        {"HIGH","NO","COMPLETE","SHORT","MATCH","G"},
        {"LOW","YES","COMPLETE","SHORT","MATCH","G"},
        {"HIGH","YES","COMPLETE","LONG","MATCH","G"},
        {"LOW","NO","INCOMPLETE","LONG","MATCH","G"},
        {"HIGH","NO","INCOMPLETE","SHORT","MATCH","G"},
        {"LOW","YES","COMPLETE","LONG","MISMATCH","S"},
        {"HIGH","YES","INCOMPLETE","LONG","MISMATCH","S"},
        {"HIGH","YES","INCOMPLETE","LONG","MATCH","S"},
        {"HIGH","NO","INCOMPLETE","LONG","MISMATCH","S"},
        {"LOW","YES","INCOMPLETE","SHORT","MISMATCH","S"},
        {"HIGH","YES","COMPLETE","LONG","MISMATCH","S"}
    };

    const int N = sizeof(training) / sizeof(training[0]);

    const string categories[5][2] = {
        {"LOW","HIGH"},
        {"NO","YES"},
        {"COMPLETE","INCOMPLETE"},
        {"SHORT","LONG"},
        {"MATCH","MISMATCH"}
    };





// Return the category index for a feature.
    // Feature numbers: 0 amount, 1 previous,
    // 2 documents, 3 delay, 4 description match.
    int getIndex(string value, int feature) {
        for (int i = 0; i < 2; i++) {
            if (value == categories[feature][i]) {
                return i;
            }
        }
        return -1;
    }

    string getFeature(const Claim& c, int feature) {
        if (feature == 0) return c.amount;
        if (feature == 1) return c.previous;
        if (feature == 2) return c.documents;
        if (feature == 3) return c.delay;
        return c.match;
    }

    int classCount(string label) {
        int count = 0;
        for (int i = 0; i < N; i++) {
            if (training[i].label == label) {
                count++;
            }
        }
        return count;
    }

    // Conditional probability with Laplace smoothing.
    double conditionalProbability(
        string label, int feature, string value) {

        int totalInClass = classCount(label);
        int valueCount = 0;

        for (int i = 0; i < N; i++) {
            if (training[i].label == label &&
                getFeature(training[i], feature) == value) {
                valueCount++;
            }
        }

        // Two possible categories for every feature.
        return (valueCount + 1.0) / (totalInClass + 2.0);
    }





int main() {
        Claim input;
        cout << "INSURANCE CLAIM FRAUD SCREENING\n";
        cout << "Enter values exactly as shown.\n\n";

        cout << "Claim amount (LOW/HIGH): ";
        cin >> input.amount;
        cout << "Previous claims (NO/YES): ";
        cin >> input.previous;
        cout << "Documents (COMPLETE/INCOMPLETE): ";
        cin >> input.documents;
        cout << "Report delay (SHORT/LONG): ";
        cin >> input.delay;
        cout << "Description (MATCH/MISMATCH): ";
        cin >> input.match;

        string values[5] = {
            input.amount, input.previous, input.documents,
            input.delay, input.match
        };

        for (int f = 0; f < 5; f++) {
            if (getIndex(values[f], f) == -1) {
                cout << "\nInvalid input. Please use the listed values.\n";
                return 1;
            }
        }

        double scoreG = classCount("G") / double(N);
        double scoreS = classCount("S") / double(N);

        for (int f = 0; f < 5; f++) {
            scoreG *= conditionalProbability("G", f, values[f]);
            scoreS *= conditionalProbability("S", f, values[f]);
        }

        cout << fixed << setprecision(6);
        cout << "\nGenuine class score: " << scoreG << "\n";
        cout << "Suspicious class score: " << scoreS << "\n";

        if (scoreS > scoreG) {
            cout << "\nResult: FLAG FOR HUMAN REVIEW\n";
        } else {
            cout << "\nResult: NO FLAG FROM THIS PROTOTYPE\n";
        }

        cout << "\nThis result is not proof of fraud and must not\n";
        cout << "be used to reject or deny an insurance claim.\n";
        cout << "A trained human reviewer must verify the evidence.\n";
        return 0;
    }
