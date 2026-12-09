#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <cmath>

using namespace std;

// Find X, involves reading the input sentences backwards... AI helped :/
struct Equation {
    map<string, double> coeffs;
    double rhsX = 0;
    double rhsY = 0;
};

int main() {
    ifstream inputFile("input.txt");
    vector<Equation> eqs;
    map<string, int> varIndex;
    vector<string> indexVar;

    auto getId = [&](const string& name) {
        if (!varIndex.count(name)) {
            int id = indexVar.size();
            varIndex[name] = id;
            indexVar.push_back(name);
        }
        return varIndex[name];
    };

    string line;
    while (getline(inputFile, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        Equation eq;
        if (line.find("is at") != string::npos) {
            string name = line.substr(0, line.find(" is at"));
            double x = stod(line.substr(line.find("is at") + 5, line.find(",") - (line.find("is at") + 5)));
            double y = stod(line.substr(line.find(",") + 1));
            getId(name);
            eq.coeffs[name] += 1.0;
            eq.rhsX = x;
            eq.rhsY = y;
            eqs.push_back(eq);
        }
        else if (line.find(" from ") != string::npos) {
            string name = line.substr(0, line.find(" is "));
            double dx = stod(line.substr(line.find(" is ") + 4, line.find(",") - (line.find(" is ") + 4)));
            double dy = stod(line.substr(line.find(",") + 1, line.find(" from") - (line.find(",") + 1)));
            string from = line.substr(line.find(" from ") + 6);
            getId(name); getId(from);
            eq.coeffs[name] += 1.0;
            eq.coeffs[from] -= 1.0;
            eq.rhsX = dx;
            eq.rhsY = dy;
            eqs.push_back(eq);
        }
        else if (line.find(" between ") != string::npos) {
            string name = line.substr(0, line.find(" is "));
            string a = line.substr(line.find(" between ") + 9, line.find(" and") - (line.find(" between ") + 9));
            string b = line.substr(line.find(" and ") + 5);
            getId(name); getId(a); getId(b);
            eq.coeffs[a] += 1.0;
            eq.coeffs[b] += 1.0;
            eq.coeffs[name] -= 2.0;
            eq.rhsX = 0;
            eq.rhsY = 0;
            eqs.push_back(eq);
        }
    }
    inputFile.close();

    int nVars = indexVar.size();
    int nEqs = eqs.size();
    // Augmented matrix: [coeffs... | rhsX | rhsY]
    vector<vector<double>> mat(nEqs, vector<double>(nVars + 2, 0.0));
    for (int r = 0; r < nEqs; ++r) {
        for (auto& [name, c] : eqs[r].coeffs) {
            mat[r][varIndex[name]] = c;
        }
        mat[r][nVars] = eqs[r].rhsX;
        mat[r][nVars + 1] = eqs[r].rhsY;
    }

    // Reduced Row Echelon Form (RREF)
    int pivotRow = 0;
    vector<int> pivotCol(nEqs, -1);
    for (int col = 0; col < nVars && pivotRow < nEqs; ++col) {
        int sel = pivotRow;
        for (int r = pivotRow + 1; r < nEqs; ++r) {
            if (abs(mat[r][col]) > abs(mat[sel][col])) sel = r;
        }
        if (abs(mat[sel][col]) < 1e-9) continue;

        swap(mat[pivotRow], mat[sel]);
        double div = mat[pivotRow][col];
        for (int c = col; c <= nVars + 1; ++c) mat[pivotRow][c] /= div;

        for (int r = 0; r < nEqs; ++r) {
            if (r != pivotRow && abs(mat[r][col]) > 1e-9) {
                double factor = mat[r][col];
                for (int c = col; c <= nVars + 1; ++c) {
                    mat[r][c] -= factor * mat[pivotRow][c];
                }
            }
        }
        pivotCol[pivotRow] = col;
        pivotRow++;
    }

    // Extract every uniquely solved variable
    map<string, pair<long long, long long>> solved;
    for (int r = 0; r < pivotRow; ++r) {
        int col = pivotCol[r];
        bool unique = true;
        for (int c = col + 1; c < nVars; ++c) {
            if (abs(mat[r][c]) > 1e-9) { unique = false; break; }
        }
        if (unique) {
            solved[indexVar[col]] = {llround(mat[r][nVars]), llround(mat[r][nVars + 1])};
        }
    }

    cout << "Solved " << solved.size() << " / " << nVars << " landmarks.\n";
    if (solved.count("X")) {
        cout << "X: " << solved["X"].first << ", " << solved["X"].second << "\n";
    }
}
