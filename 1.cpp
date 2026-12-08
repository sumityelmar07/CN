
#include <iostream>
#include <string>
using namespace std;

int main()
{
    string data;

    cout << "Enter binary data: ";
    cin >> data;

    // Validate input
    for (char bit : data)
    {
        if (bit != '0' && bit != '1')
        {
            cout << "Invalid binary input!";
            return 0;
        }
    }

    cout << "\nInput Data: " << data << endl;

    // 1. Unipolar NRZ
    cout << "\n1. Unipolar NRZ: ";
    for (char bit : data)
    {
        cout << (bit == '1' ? "+1 " : "0 ");
    }

    // 2. Polar NRZ-L
    cout << "\n2. Polar NRZ-L: ";
    for (char bit : data)
    {
        cout << (bit == '1' ? "+1 " : "-1 ");
    }

    // 3. NRZ-I
    cout << "\n3. NRZ-I: ";
    int level = -1;

    for (char bit : data)
    {
        if (bit == '1')
            level = -level;

        cout << level << " ";
    }

    // 4. Bipolar AMI
    cout << "\n4. Bipolar AMI: ";
    int last = -1;

    for (char bit : data)
    {
        if (bit == '1')
        {
            last = -last;
            cout << last << " ";
        }
        else
        {
            cout << "0 ";
        }
    }

    // 5. Manchester Encoding
    cout << "\n5. Manchester Encoding: ";
    for (char bit : data)
    {
        if (bit == '1')
            cout << "L H ";
        else
            cout << "H L ";
    }

    // 6. Differential Manchester
    cout << "\n6. Differential Manchester: ";
    int previous = 1;

    for (char bit : data)
    {
        if (bit == '0')
            previous = -previous;

        cout << previous << " ";

        previous = -previous;

        cout << previous << " ";
    }

    cout << endl;

    return 0;
}
