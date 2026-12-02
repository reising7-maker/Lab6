// Computer Science
// Levi Reising

#include <iostream>
#include <fstream>

using namespace std;

int main()
{
    ifstream infile;
    infile.open("C:/Users/reising7/source/repos/Lab6/BinaryIn.dat");


    char digit = 0;

    int decimal = 0;
    int binary = 0;
    int badDigit = 0;
    int started = 0;

    cout << "Binary          Decimal" << endl;

    while (infile.get(digit))
    {
        if (digit == '\r')
        {
            // Ignore carriage return
        }
        else if (digit == '\n')
        {
            if (started == 1)
            {
                if (badDigit == 1)
                {
                    cout << "Bad digit on input" << endl;
                }
                else
                {
                    cout << binary << "              " << decimal << endl;
                }
            }

            decimal = 0;
            binary = 0;
            badDigit = 0;
            started = 0;
        }
        else if ((digit == ' ' || digit == '\t' || digit == '_') && started == 0)
        {
            // Ignore spaces before the number
        }
        else if (digit == '0' || digit == '1')
        {
            started = 1;

            if (badDigit == 0)
            {
                binary = (binary * 10) + (digit - '0');
                decimal = (decimal * 2) + (digit - '0');
            }
        }
        else
        {
            started = 1;
            badDigit = 1;
        }
    }

    if (started == 1)
    {
        if (badDigit == 1)
        {
            cout << "Bad digit on input" << endl;
        }
        else
        {
            cout << binary << "              " << decimal << endl;
        }
    }

    infile.close();

    return 0;
}