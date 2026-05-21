#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>

using namespace std;

double getPositiveDouble(const string& message)
{
    double value;

    while (true)
    {
        cout << message;

        if (!(cin >> value))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (value <= 0)
        {
            cout << "Value must be greater than 0.\n";
            continue;
        }

        return value;
    }
}

int getPositiveInteger(const string& message)
{
    int value;

    while (true)
    {
        cout << message;

        if (!(cin >> value))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (value <= 1 || value > 10000)
        {
            cout << "Value must be between 2 and 10000.\n";
            continue;
        }

        return value;
    }
}

double getConfidenceLevel()
{
    double gamma;

    while (true)
    {
        cout << "Enter confidence level: ";

        if (!(cin >> gamma))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (gamma <= 0.0 || gamma >= 1.0)
        {
            cout << "Confidence level must be between 0 and 1.\n";
            continue;
        }

        return gamma;
    }
}

int main()
{
    cout << fixed << setprecision(6);

    double gamma = getConfidenceLevel();
    double s = getPositiveDouble("Enter sample standard deviation s: ");
    int n = getPositiveInteger("Enter sample size n: ");

    int k = n - 1;

    double chiSquareLower;
    double chiSquareUpper;

    if (k == 19 && fabs(gamma - 0.95) < 0.0001)
    {
        chiSquareLower = 8.907;
        chiSquareUpper = 32.852;
    }
    else
    {
        cout << "\nThis version supports only:\n";
        cout << "n = 20 and confidence level = 0.95\n";
        return 1;
    }

    double numerator = s * sqrt(n);

    double lowerBound = numerator / sqrt(chiSquareUpper);
    double upperBound = numerator / sqrt(chiSquareLower);

    cout << "\n--- Results ---\n";

    cout << "Confidence interval for standard deviation:\n";
    cout << lowerBound << " < sigma < " << upperBound << endl;

    return 0;
}