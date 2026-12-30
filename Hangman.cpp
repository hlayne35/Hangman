#include <iostream>
#include <string>
#include <algorithm>
#include <utility>
#include <chrono>
#include <thread>
#include <cstdlib>
#include <iterator>



// Clear the screen before printing more
void ClearAll()
{
#ifdef WIN32
    std::system("cls");
    std::system("cls");
#else
    // Assume POSIX
    std::system ("clear");
    std::system ("clear");
#endif
}

// Pause on this screen for x seconds
void Sleepy(int Time)
{
    std::this_thread::sleep_for(std::chrono::seconds(Time));
}

// Capitalize all letters in string
void MakeUp(std::string::iterator InputBegin, std::string::iterator InputEnd)
{
    transform(InputBegin, InputEnd, InputBegin, ::toupper);
}
// Alternate function to capitalize
void MakeUp(std::string& Word)
{
	MakeUp(Word.begin(), Word.end());
}

// Print error message and get new input
std::string Invalid(std::string Input)
{
    std::cout << "\n" << Input << " was invalid, please type valid input" << "\n" << std::endl;
    std::getline (std::cin, Input);
    std::cout << std::endl;
    MakeUp(Input.begin(), Input.end());
    return Input;
}

// Check if Master input any letters
bool HasAlpha(const std::string& Answer)
{
    for (const char i: Answer)
    {
        if (i >= 'A' && i <= 'Z')
        {
            return true;
        }
    }
    return false;
}

// Turn user input into a single char
char GetLet()
{
    std::string NewChar;
    std::getline (std::cin, NewChar);
    MakeUp(NewChar.begin(), NewChar.end());
    while (NewChar.empty() || !(NewChar[0] >= 'A' && NewChar[0] <= 'Z'))
    {
        NewChar = Invalid(NewChar);
    }
    char Letter = NewChar[0];
    if(NewChar == "HELP")
    {
        Letter = '?';
    }
    return Letter;
}

// Print letters that haven't been guessed
void AlphaLeft(const std::string& Guesses)
{
    std::string Alphabet = "A B C D E F G H I J K L M N O P Q R S T U V W X Y Z";
    for (const char i: Guesses)
    {
        if (Alphabet.find(i) != std::string::npos)
        {
            std::replace (Alphabet.begin(), Alphabet.end(), i, '-');
        }
    }
    std::cout << Alphabet << "\n" << std::endl;
}

// Print word representing lost tries
void ChanceUsed(bool WoF, int Tries)
{
    std::string Losing;
    if (!WoF)
    {
        Losing = "HANGMAN";
    }
    else
    {
        Losing = "WHEELOFFORTUNE";
    }
    // Print letters from losing guesses array
    for (int i = 0; i < Tries; i++)
    {
       std::cout << Losing[i];
    }
    for (int i = Tries; i < static_cast<int>(Losing.size()); i++)
    {
        std::cout << "*";
    }
    std::cout << std::endl;
}

// Create initial string of blank letters
std::string MakeBlanks(const std::string& Answer)
{
    std::string Blanks;
    for (const char i: Answer)
    {
        if(i >= 'A' && i <= 'Z')
        {
            Blanks.push_back('_');
        }
        else
        {
            Blanks.push_back(i);
        }
    }
    return Blanks;
}

// Fill in blanks with correct letters
void FillBlanks(char Letter, const std::string& Answer, std::string::iterator BlanksBegin)
{
    for (int i = 0; i < static_cast<int>(Answer.size()); i++)
    {
        if(Answer[i] == Letter)
        {
            *std::next(BlanksBegin, i) = Letter;
        }
    }
}

// Display current game data for player
void DisplayAll(const std::string& Blanks, const std::string& Guesses, bool WoF, int Tries)
{
    ClearAll();
    AlphaLeft(Guesses);
    //std::cout << "\n" << Guesses << "\n" << std::endl;
    ChanceUsed(WoF, Tries);
    std::cout << "\n" << Blanks << "\n" << std::endl;
}

// Automatically fill some blanks first turn
void GetHelp(const std::string& Answer, std::string& Guesses, std::string::iterator BlanksBegin)
{
    std::string Choice;
    std::string Consonant = "RSTLN";
    std::string Vowel = "AEIOU";
    std::cout << "\n" << "Choose 'CONSONANT' or 'VOWEL'" << "\n" << std::endl;
    std::getline(std::cin, Choice);
    MakeUp(Choice.begin(), Choice.end());
    while (Choice[0] != 'C' && Choice[0] != 'V')
    {
        Choice = Invalid(Choice);
    }
    if (Choice[0] == 'C')
    {
        Choice = "RSTLN";
    }
    else if (Choice[0] == 'V')
    {
        Choice = "AEIOU";
    }
    for (char i: Choice)
    {
        Guesses.push_back(i);
        FillBlanks(i, Answer, BlanksBegin);
    }
}



///////////     The actual game code!!!     ///////////
bool Hangman()
{
    ClearAll();
    std::string Answer;
    std::string Blanks;
    std::string Mode;
    bool WoF = false;
    char Letter = 0;
    std::string Guesses;
    int Max = 0;
    int Tries = 0;

    std::cout << "Master, enter your chosen word or phrase:" << "\n" << "\n";
    std::getline (std::cin, Answer);
    MakeUp(Answer.begin(), Answer.end());
    while (Answer.empty() || !HasAlpha(Answer))
    {
        Answer = Invalid(Answer);
    }
    std::cout << "\n" << Answer << std::endl;

    Blanks = MakeBlanks(Answer);

    Sleepy(3);
    ClearAll();

    std::cout << "Player, choose game mode: type 'NORMAL' or 'FORTUNE'" << "\n" << "\n";
    std::getline (std::cin, Mode);
    MakeUp(Mode.begin(), Mode.end());
    while ((Mode[0] != 'N') && (Mode[0] != 'F'))
    {
        Mode = Invalid(Mode);
    }
    if (Mode[0] == 'N')
    {
        Mode = "NORMAL";
        Max = 7;
    }
    else if (Mode[0] == 'F')
    {
        Mode = "FORTUNE";
        Max = 14;
        WoF = true;
    }
    std::cout << "\n" << "You chose: " << Mode << "\n";
    std::cout << "You get " << Max << " attempts" << "\n" << "\n";
    std::cout << "Note that if you enter more than one letter," << "\n";
    std::cout << "only the first letter will be your guess" << "\n";
    std::cout << "\n" << "Type 'HELP' for help on first turn only" << std::endl;
    Sleepy(7);
    ClearAll();

    std::cout << Blanks << "\n" << std::endl;

    while (Tries < Max)
    {
        DisplayAll(Blanks, Guesses, WoF, Tries);
        Letter = GetLet();
        // Check if guesses have been made before offering Help
        if (Letter == '?')
        {
            if (Guesses.empty())
            {
                GetHelp(Answer, Guesses, Blanks.begin());
                Tries += 5;

                    if (Blanks == Answer)
                    {
                        DisplayAll(Blanks, Guesses, WoF, Tries);
                        std::cout << Answer << " is the correct answer!" << "\n";
                        return true;
                    }
            }
            else
            {
                std::cout << "'HELP' is only available on the first turn" << std::endl;
                Sleepy(2);
            }
            continue;
        }
        // Check if letter has already been guessed
        if (Guesses.find(Letter) != std::string::npos)
        {
            std::cout << "Please enter a new letter" << "\n";
            Sleepy(2);
            continue;
        }
        // Record the new guess
        Guesses.push_back(Letter);
        // Score the guess
        if (Answer.find(Letter) != std::string::npos)
        {
            FillBlanks(Letter, Answer, Blanks.begin());
        }
        else
        {
            Tries++;
        }
        // Check for victory
        if (Blanks == Answer)
        {
            DisplayAll(Blanks, Guesses, WoF, Tries);
            std::cout << Answer << " is the correct answer!" << "\n";
            return true;
        }
    }
    // Display failure
    if (Blanks != Answer)
    {
        DisplayAll(Blanks, Guesses, WoF, Tries);
        std::cout << "Sorry, the answer was " << Answer << "\n";
        return false;
    }
    return false;
}
///////////         (end game code)         ///////////



// Print win or loss, ask to play again
bool Game()
{
    bool Results = Hangman();
    std::cout << "\n";
    if (Results)
    {
        std::cout << "\n" << "YOU WON" << "\n" << "\n";
    }
    else
    {
        std::cout << "\n" << "YOU LOST" << "\n" << "\n";
    }

    std::cout << "Do you want to play again: type 'YES' or 'NO'" << "\n" << "\n";
    std::string Replay;
    std::getline (std::cin, Replay);
    MakeUp(Replay.begin(), Replay.end());
    while ((Replay[0] != 'Y') && (Replay[0] != 'N'))
    {
        Replay = Invalid(Replay);
    }
    if (Replay[0] == 'Y')
    {
        std::cout << std::endl;
        return true;
    }
    else if (Replay[0] == 'N')
    {
        std::cout << std::endl;
        return false;
    }
    return false;
}

// Reset whole game loop until no replay
int main()
{
    bool Play = true;
    while (Play)
    {
        Play = Game();
    }
    return 0;
}


