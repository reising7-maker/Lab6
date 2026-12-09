// Computer Science
// Levi Reising

#include <iostream>
#include <fstream>

using namespace std;


/*Displays the column headings for the binary and decimal numbers.
Precondition:
- The program must be started.

Postcondition:
- The headings are displayed.*/
void Heading();


/*Reads the binary input file one character at a time.
Precondition:
- The input file must be opened.

Postcondition:
- Every line in the file has been read and processed.
- The binary numbers have been converted into decimal numbers.*/
void ReadFile(ifstream& infile);


/*Determines what to do with each character from the file.
Precondition:
- A character must have been read from the input file.

Postcondition:
- The character is either ignored, converted, or marked as invalid.
- When a new line is reached, the previous number is printed and variables are reset.*/
void ProcessDigit(char digit, int& binary, int& decimal, int& badDigit, int& reading, int& binaryCount);


/*Converts the binary digit into its decimal value.
Precondition:
- The number cant have an invalid character.

Postcondition:
- The binary and decimal numbers are updated.
- The number of binary digits is increased by one.*/
void Convert(char digit, int& binary, int& decimal, int& binaryCount);


/*Displays the binary number and its decimal number.
Precondition:
- A number must have been read.
- The number must be checked for invalid characters.

Postcondition:
- The binary number and decimal shown.
- If an invalid character was found, an error message is displayed.*/
void Print(int binary, int decimal, int badDigit, int reading, int binaryCount);


/*Resets the variables before reading the next binary number.
Precondition:
- The previous line must have finished being processed.

Postcondition:
- All variables are reset to their starting values.*/
void Reset(int& binary, int& decimal, int& badDigit, int& reading, int& binaryCount);


int main()//--------------------------------------------------------------------------------------------------------------------------------------
{
    // Declares the input file stream
    ifstream infile;

    // Opens the Binary file
    infile.open("C:/Users/reising7/source/repos/Lab6/BinaryIn.dat");

    // Checks if the file was opened
    if (!infile)
    {
        cout << "Error opening file";
        return 1;
    }

    Heading();
    ReadFile(infile);

    infile.close();    // Closes the input file

    return 0;
}


// Displays the column headings
void Heading()//---------------------------------------------------------------------------------------------------------------------------------
{
    cout << "Binary              Decimal" << endl;
}


// Reads the file one character at a time
void ReadFile(ifstream& infile)//-----------------------------------------------------------------------------------------------------------------
{
    // Creates variables
    char digit = 0;
    int binary = 0;
    int decimal = 0;
    int badDigit = 0;
    int reading = 0;
    int binaryCount = 0;

    // Reads the file until it reaches the end
    while (infile.get(digit))
    {
        ProcessDigit(digit, binary, decimal, badDigit, reading, binaryCount);
    }

    // Prints the last number if the file doesn't end with a newline
    Print(binary, decimal, badDigit, reading, binaryCount);
}


// Determines what to do with each character
void ProcessDigit(char digit, int& binary, int& decimal, int& badDigit, int& reading, int& binaryCount)//---------------------------------------
{
    // Checks if it reached the end of the line
    if (digit == '\n')
    {
        Print(binary, decimal, badDigit, reading, binaryCount);

        Reset(binary, decimal, badDigit, reading, binaryCount);
    }
    // Ignores spaces, tabs, and underscores if it hasn't started reading
    else if ((digit == ' ' || digit == '\t' || digit == '_') && reading == 0)
    {
        // Goes to the next character
    }
    // Checks if the character is a 0 or 1
    else if (digit == '0' || digit == '1')
    {
        reading = 1;

        // Converts the number
        /*Changed after interview. Originally didnt use if statement for if
        there was a bad number before it (made calculations longer).
        Now it doesnt calculate the rest if there was a bad number before it.*/
        if (badDigit != 1)
        {
            Convert(digit, binary, decimal, binaryCount);
        }
    }
    // Handles any character that isn't allowed
    else
    {
        // Sets it to reading if there is any letter and makes it a bad digit
        reading = 1;
        badDigit = 1;
    }
}


// Converts a valid binary digit into decimal
void Convert(char digit, int& binary, int& decimal, int& binaryCount)//---------------------------------------------------------------------
{
    // Counts how many binary digits are in the number for spaces
    binaryCount++;

    // Adds the new digit to the original binary number.
    binary = (binary * 10) + (digit - '0'); //Subtracting the character 0 so it turns into the integer 0 or 1

    // Doubles the decimal value and adds 1
    if (digit == '1')
    {
        decimal = decimal * 2 + 1;
    }
    // Doubles the decimal value and adds 0
    else
    {
        decimal = decimal * 2 + 0;
    }
}


//Displays the binary number and its decimal equivalent
void Print(int binary, int decimal, int badDigit, int reading, int binaryCount)//----------------------------------------------------------
{
    // Checks if the number contained an invalid character
    if (badDigit == 1)
    {
        cout << "Bad digit on input" << endl;
    }
    else
    {
        cout << binary;
  
        // Adjusts the spaces based on the number of binary digits
        for (int i = 0; i < 20 - binaryCount; i++) //i represents spaces between so if there are more digits there are less spaces.
        {
            cout << " ";
        }
  
        cout << decimal << endl;
    }
    
}


//Resets the variables before reading the next number
void Reset(int& binary, int& decimal, int& badDigit, int& reading, int& binaryCount)//----------------------------------------------------
{
    binary = 0;
    decimal = 0;
    badDigit = 0;
    reading = 0;
    binaryCount = 0;
}