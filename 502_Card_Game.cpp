/*Programing Fundamental Final Project 502 Cards Game 
Participants :
Student 1: BAckend Aazar Khan : Roll No i263197
Student 2: Frontend Hassan Ali : Roll No i263298
*/



#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <string>
#include <windows.h>
#include <fstream>
using namespace std;

void setColor(int textColor, int bgColor)
{HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(console, (bgColor << 4) | textColor);}

const int BLUE = 9;
const int CYAN = 11;
const int MAGENTA = 13;
const int YELLOW = 14;
const int BLACK = 0;
const int WHITE = 7;
const int GREY = 8;
const int LIGHT_GREEN = 10;
const int LIGHT_RED = 12;
const int BRIGHT_WHITE = 15;
const int SPADES = 0;
const int HEARTS = 1;
const int DIAMONDS = 2;
const int CLUBS = 3;

void clearScreen()
{
	system("CLS");
}
int getSuit(int card){
    return card / 13;}
int getValue(int card)
{return card % 13;
}
string suitSymbol(int card)
{
int suit = getSuit(card);
if (suit ==SPADES)
{
      return"\xE2\x99\xA0";
    }
   else if (suit== HEARTS)
   {
    return"\xE2\x99\xA5";}
    else if (suit ==DIAMONDS){
    return"\xE2\x99\xA6";}
    return"\xE2\x99\xA3";
}
string valueText(int card){
int value= getValue(card);
if (value == 0){
    return"A";}
else if(value == 10){
    return"J";}
else if (value ==11)
{
    return"Q";}
    else if(value == 12){
        return"K";}
    return to_string(value + 1);}

string cardName(int card)
{
    return valueText(card) +suitSymbol(card);
}
void printValue(int card){
cout<<valueText(card);}

void printSuit(int card){
    cout<<suitSymbol(card);
}

void printPadding(int card)
{
if (getValue(card)== 9)
{
    cout<<" |";}
    else{
    cout<<"  |";}
}

void printCard(int card, int borderColor, int indent = 0)
{ string pad(indent,' ');
    setColor(borderColor, BLACK);
    cout<<pad<< " +-----+\n"<<pad<<" | ";
    printValue(card);
    if (getSuit(card) ==HEARTS || getSuit(card)== DIAMONDS)
    {
        setColor(LIGHT_RED, BLACK);
    }
    printSuit(card);
    setColor(borderColor,BLACK);
    printPadding(card);
    cout<<"\n"<<pad<<" +-----+\n";
    setColor(WHITE, BLACK);
}

void showInstructions()
{
    
 
setColor(WHITE, BLACK);

for (int i = 0; i < 1; i++)
{
    cout<<"----------------------------------------------"<<endl;
}

cout<<"                  INSTRUCTIONS"<<endl;
cout<<"----------------------------------------------"<<endl;

setColor(LIGHT_RED, BLACK);
cout<<"1. ";
setColor(WHITE, BLACK);
cout<<"Each player gets 7 cards. Empty your hand to win."<<endl;

setColor(LIGHT_RED, BLACK);
cout<<"2. ";
setColor(WHITE, BLACK);
cout<<"Match the top card by suit or value, or press 0 to draw."<<endl;

setColor(LIGHT_RED, BLACK);
cout<<"3. ";
setColor(WHITE,BLACK);
cout<<"J  : play on any card and choose the next suit."<<endl;

setColor(LIGHT_RED,BLACK);
cout<<"4. ";
setColor(WHITE, BLACK);
cout<<"2  : next player draws 2 (answer with a 2)."<<endl;

setColor(LIGHT_RED, BLACK);
cout<<"5. ";
setColor(WHITE, BLACK);
cout<<"A\xE2\x99\xA0 : next player draws 5 (answer with any Ace)."<<endl;

setColor(LIGHT_RED, BLACK);
cout << "6. ";
setColor(WHITE, BLACK);
cout<<"8  : next player is skipped (answer with an 8)."<<endl;

setColor(LIGHT_RED, BLACK);
cout<<"7. ";
setColor(WHITE,BLACK);
cout<<"7";
setColor(LIGHT_RED,BLACK);
cout<<"\xE2\x99\xA5";
setColor(WHITE, BLACK);
cout<<" : play it and you win the round at once!"<<endl;

setColor(LIGHT_RED, BLACK);
cout<<"8. ";
setColor(WHITE, BLACK);
cout<<"Cards left in your hand are added to your total."<<endl;

setColor(WHITE, BLACK);
cout<<"9. Reach 502 points and you lose the game."<<endl;

cout<<"----------------------------------------------"<<endl;
cout<<"(Press Enter to return to the Main Menu...)";

}

int readChoice(int low, int high, string prompt="Enter input: ", int promptColor =11)
{
    string input;
    while (true)
    {
setColor(promptColor,0);
    cout<<prompt;
    setColor(7, 0);
    cin>>input;
    if (cin.fail()){
    exit(0);}
bool valid= true;
for(size_t i = 0; i<input.length(); i++){
    if(input[i]< '0' || input[i]> '9'){
valid = false;}}
if(input.length()== 0 || input.length() >9)
{
valid = false;
    }
    if (valid)
    {
    int choice = stoi(input);
    if (choice >=low &&choice <= high)
    {
    return choice;
    }
}
        prompt ="Please enter a number from " +to_string(low) +" to " + to_string(high) +": ";
        promptColor = 12;
}
}

void setupPlayers(string names[],int colors[], bool isComputer[],bool vsComputer)
{
    if (vsComputer == true)
    {
        setColor(11, 0);
        cout<<"Enter your name:"<<endl;
        setColor(7, 0);
        cin>>names[0];
        cin.ignore(1000,'\n');
        while (names[0]== "Computer")
        {
            setColor(11, 0);
            cout <<"Enter your name: "<< endl;
            setColor(7, 0);
            cin >> names[0];
            cin.ignore(1000,'\n');
        }
        names[1] = "Computer";
        setColor(10, 0);
        cout<<"Computer mode"<<endl;
        setColor(7, 0);
        isComputer[0] = false;
        isComputer[1] = true;
        setColor(14,0);
        cout<<"Chose your color: "<<endl;
        setColor(9, 0);
        cout<<"1 =Blue"<<endl;
        setColor(11, 0);
        cout<<"2 = Cyan"<<endl;
        setColor(13, 0);
        cout<<"3 = Magenta"<<endl;
        setColor(14, 0);
        cout<<"4 = Yellow"<<endl;
        setColor(7, 0);
        colors[0] =readChoice(1, 4);
        switch (colors[0])
        {
        case 1:
            colors[0] = BLUE;
            break;
        case 2:
            colors[0]= CYAN;
            break;
        case 3:
            colors[0] = MAGENTA;
            break;
        case 4:
            colors[0] = YELLOW;
            break;
        }
        if (colors[0] ==BLUE)
        {
            colors[1] = CYAN;
        }
        else
        {
            colors[1] = BLUE;
        }
    }
    else
    {
setColor(10, 0);
cout<<"2 player mode"<<endl;
setColor(7, 0);
setColor(11, 0);
cout<<"Enter Player1 name: "<<endl;
        setColor(7, 0);
        cin >> names[0];
        cin.ignore(1000, '\n');
        setColor(11, 0);
        cout<<"Enter Player2 name: "<<endl;
        setColor(7, 0);
        cin >> names[1];
        cin.ignore(1000, '\n');
        while (names[0] == names[1])
        {
            setColor(12, 0);
            cout<<"That name is already taken. Enter a different name: "<<endl;
            setColor(7, 0);
            cin>>names[1];
            cin.ignore(1000, '\n');
        }
        isComputer[0] = false;
        isComputer[1] = false;
        setColor(14, 0);
        cout<<"Chose your color: "<<endl;
        setColor(9, 0);
        cout<<"1 = Blue"<<endl;
        setColor(11, 0);
        cout<<"2 = Cyan"<<endl;
        setColor(13, 0);
        cout<<"3 =Magenta"<<endl;
        setColor(14, 0);
        cout<<"4 =Yellow"<<endl;
        setColor(7, 0);
        colors[0] =readChoice(1, 4);
        switch (colors[0])
        {
        case 1:
            colors[0] =BLUE;
            break;
        case 2:
            colors[0]= CYAN;
            break;
        case 3:
            colors[0] = MAGENTA;
            break;
        case 4:
            colors[0] = YELLOW;
            break;
        }
        setColor(14, 0);
        cout<<"Chose your color: "<<endl;
        setColor(9, 0);
        cout<<"1 = Blue"<<endl;
        setColor(11, 0);
        cout<<"2 = Cyan"<<endl;
        setColor(13, 0);
        cout<<"3 = Magenta"<< endl;
        setColor(14, 0);
        cout<<"4 = Yellow"<<endl;
        setColor(7, 0);
        colors[1] = readChoice(1, 4);
        switch (colors[1])
        {
        case 1:
            colors[1] = BLUE;
            break;
        case 2:
            colors[1] = CYAN;
            break;
        case 3:
            colors[1] =MAGENTA;
            break;
        case 4:
            colors[1]= YELLOW;
            break;
        }
        while (colors[0] ==colors[1])
        {
            setColor(12, 0);
            cout<<"That colour is already taken."<<endl;
            setColor(14, 0);
            cout<<"Chose your color: "<<endl;
            setColor(9, 0);
            cout<<"1 = Blue"<<endl;
            setColor(11, 0);
            cout<<"2 = Cyan"<<endl;
            setColor(13, 0);
            cout<<"3 = Magenta"<<endl;
            setColor(14, 0);
            cout<<"4 = Yellow"<<endl;
            setColor(7, 0);
            colors[1] = readChoice(1, 4);
            switch (colors[1])
            {
            case 1:
                colors[1] = BLUE;
                break;
            case 2:
                colors[1] = CYAN;
                break;
            case 3:
                colors[1] = MAGENTA;
                break;
            case 4:
                colors[1] = YELLOW;
                break;
    }}
}
}

void showScoreboard(string names[], int colors[], int totals[], int handSize[], int roundNumber,
                    int currentPlayer)
{
    string right ="ROUND " + to_string(roundNumber);
    string left = "   502 CARD GAME";
    int gap = 50 - (int)left.length() - (int)right.length() - 3;
    if (gap < 1)
    {
        gap = 1;
    }
setColor(11, 0);
cout<<"==================================================\n";
setColor(14, 0);
cout<<left<<string(gap, ' ') <<right << "\n";
setColor(11, 0);
cout<<"==================================================\n";
setColor(7, 0);
cout<<"   " << setw(16) << std::left <<"Player" << std::right<<setw(7) << "Total"<<setw(18) << "Cards in hand" << "\n";
setColor(11, 0);
cout << "--------------------------------------------------\n";
for (int i = 0; i < 2; i++)
{
setColor(14, 0);
if(i == currentPlayer)
{
    cout<<">>";}
    else{
    cout<< "   ";}
    setColor(colors[i], BLACK);
    string shown = names[i];
    if (shown.length() > 15)
    {shown = shown.substr(0, 15);}
    cout<<shown <<string(16 - shown.length(), ' ');
    setColor(7, 0);
    cout <<setw(7)<<totals[i] << setw(18) << handSize[i] << "\n";
    }
    setColor(11, 0);
    cout<<"--------------------------------------------------\n";
    setColor(7, 0);
}

void showTopCard(int topCard, int deckSize, int pendingDraw, bool pendingSkip, int demandSuit)
{
    setColor(11, 0);
    string pileText ="Draw pile: " + to_string(deckSize) + " cards";
    int pileGap = 26 - (int)pileText.length();
    if (pileGap < 1)
    {
        pileGap = 1;
    }
    cout<<pileText <<string(pileGap, ' ');
    setColor(14, 0);
    cout << "Top card:\n";
    setColor(7, 0);
    printCard(topCard,BRIGHT_WHITE, 26);
    if (pendingDraw >0)
    {
        setColor(12, 0);
        cout<<"Pending penalty: " <<pendingDraw <<" cards\n";
    }
    if (pendingSkip == true)
    {
        setColor(12, 0);
        cout<<"Skip pending: the next player must play an 8 or press 0\n";
    }
    if (demandSuit != -1)
    {
        setColor(14, 0);
        cout<<"Suit demanded: ";
        if (demandSuit == HEARTS || demandSuit == DIAMONDS)
        {
            setColor(12, 0);
        }
        else
        {
            setColor(7, 0);
        }
        if (demandSuit== SPADES)
        {
            cout<<"Spades";
        }
        else if (demandSuit ==HEARTS)
        {
            cout<<"Hearts";
        }
        else if (demandSuit == DIAMONDS)
        {
            cout<<"Diamonds";
        }
        else
        {
            cout<<"Clubs";
        }
        cout << "\n";
    }
    setColor(7, 0);
}


void printHand(int hand[], int handSize, bool legal[])
{
    int rowStart = 0;
    while (rowStart <handSize)
    {
        int rowEnd= rowStart + 9;
        if (rowEnd> handSize)
        {
            rowEnd = handSize;
        }
        for (int i =rowStart; i <rowEnd; i++)
        {
            setColor(legal[i] ?LIGHT_GREEN : GREY, BLACK);
            cout<<" +-----+ ";
        }
        cout<<endl;
        for (int i =rowStart; i < rowEnd; i++)
        {
            setColor(legal[i] ? LIGHT_GREEN : GREY, BLACK);
            cout<<" | ";
            printValue(hand[i]);
            if (getSuit(hand[i]) == HEARTS || getSuit(hand[i]) == DIAMONDS)
            {
                setColor(LIGHT_RED, BLACK);
            }
            printSuit(hand[i]);
            setColor(legal[i] ? LIGHT_GREEN : GREY, BLACK);
            printPadding(hand[i]);
            cout<<" ";
        }
        cout<<endl;
        for (int i = rowStart; i < rowEnd; i++)
        {
            setColor(legal[i] ? LIGHT_GREEN : GREY, BLACK);
            cout<<" +-----+ ";
        }
        cout<<endl;
        setColor(11, 0);
        for (int i =rowStart; i< rowEnd; i++)
        {
            string label = "[" + to_string(i + 1) + "]";
            int left =(9 -(int)label.length()) / 2;
            int right = 9 - (int)label.length() - left;
            cout<<string(left, ' ') << label <<string(right, ' ');
        }
        setColor(WHITE, BLACK);
        cout<<endl;
        rowStart = rowEnd;
    }
}

void showLeaderboard()
{
    ifstream file;
    file.open("highscores.txt");
    if (!file)
    {
        setColor(14, 0);
        cout<<"The Leaderboard is empty."<<endl;
        setColor(7, 0);
        return;
    }
    string name;
    int score;
    while (file>>name>>score)
    {
        setColor(11, 0);
        cout<<name<<" " <<score<<endl;
        setColor(7, 0);
    }
    file.close();
}

void saveWinner(string winnerName, int winnerScore)
{
    ifstream file;
    file.open("highscores.txt");
    int score[12];
    string name[12];
    int Recordcounter = 0;
    while (Recordcounter <11&&file >> name[Recordcounter] >>score[Recordcounter])
    {
        Recordcounter++;
    }
    file.close();
    name[Recordcounter] =winnerName;
    score[Recordcounter] = winnerScore;
    Recordcounter++;
    for (int i =0; i<Recordcounter; i++)
    {
for (int j =i + 1; j < Recordcounter; j++)
{
if (score[i]> score[j])
{
  int intswap =score[i];
   score[i]= score[j];
 score[j] =intswap;
   string strswap =name[i];
name[i] =name[j];
name[j] = strswap;}}
    }
    if (Recordcounter > 10){
        Recordcounter =10;
}
ofstream showfile;
showfile.open("highscores.txt");
    if(!showfile){
    cout<<"Unable to save leaderboard."<<endl;
    return;}
    for(int i = 0; i<Recordcounter; i++)
{
showfile<<name[i]<<" "<<score[i]<< endl;
}
showfile.close();
}



//----------------------------------------+
//  Student 1 Part : Aazar BAckend:      +
//--------------------------------------+ 
const int No_demand = -1;
const int ace =0;
const int two = 1;
const int seven= 6;
const int eight= 7;
const int jack= 10;
const int spades =0;
const int hearts = 1;
const int diamonds = 2;
const int clubs = 3;
const int ten = 9,queen = 11, king= 12; 
const int ace_OF_spades = 0;
const int seven_of_hearts = 19;

void createDeck(int deck[], int &deckSize){
for( int i =0 ; i<52 ; i++)
   { deck[i]=i;}

deckSize = 52;}

void shuffleDeck(int deck[], int deckSize)
{for(int i = deckSize - 1; i > 0;i--){
    int j = rand() % (i + 1);

        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;}
}

int drawCard(int deck[], int &deckSize,  int discardPile[], int &discardSize)
{if(deckSize > 0){
    int card = deck[deckSize - 1];
      deckSize--;

    return card;}
        if(discardSize <= 1){
        return -1;}
    int topCard = discardPile[discardSize - 1];
    int newSize = 0;
        for(int i = 0; i < discardSize- 1; i++){
        deck[newSize] = discardPile[i];
            newSize++;
        }
        deckSize = newSize;
        discardPile[0] = topCard;
        discardSize = 1;
        shuffleDeck(deck, deckSize);
    if(deckSize > 0){
int card = deck[deckSize - 1];
    deckSize--;
        return card;}

    return -1;}

bool isLegalCard(int card,int topCard,int demandSuit, int pendingDraw,bool pendingSkip)
{int cardSuit = card /13;
int cardValue = card %13;
int topSuit = topCard /13;
int topValue = topCard %13;

if(pendingDraw > 0){
if(pendingDraw == 5)
{
if(cardValue == ace){
return true;  }
return false;
    }
if(cardValue == two){
     return true;
     }
return false;}
if(pendingSkip){
    if(cardValue == eight){
    return true;}
     return false;}

    if(cardValue == jack){
        return true;
    } if(card == seven_of_hearts){
        return true;}

        if(demandSuit != No_demand){
            if(cardSuit == demandSuit){
         return true;
        }
        if(cardValue == jack){
            return true;
        }
      if(card == seven_of_hearts){
            return true;}
        return false;}
            if(cardSuit == topSuit){
        return true;}
        if(cardValue == topValue){
        return true;}
         return false;
}
	void applyCardEffect(int card, int chosenSuit,int &pendingDraw,bool &pendingSkip,int &demandSuit)
{
    int cardValue = card % 13;
	if(cardValue == two)
    {
    pendingDraw = pendingDraw + 2;
    pendingSkip = false;
    demandSuit = No_demand;
}
    else if(card == ace_OF_spades)
    {
    pendingDraw = 5;
    pendingSkip = false;
    demandSuit = No_demand;}
    else if(cardValue == ace && pendingDraw == 5)
    {   // an Ace answering the A of Spades keeps the 5-card penalty
    pendingSkip = false;
    demandSuit = No_demand;}
    else if(cardValue == eight){
    pendingSkip = true;
    demandSuit = No_demand;}
    else if(cardValue == jack)
    {
    demandSuit = chosenSuit;
    pendingSkip = false;
}
    else
    {
    pendingDraw = 0;
    pendingSkip = false;
    demandSuit = No_demand;
}
}


int getCardPoints(int card)
{
    if(card == seven_of_hearts)
    {
        return 100;
    }

    if(card == ace_OF_spades)
    {
        return 100;
    }

    int cardValue = card % 13;

    if(cardValue == two)
    {
        return 30;
    }

    if(cardValue == eight)
    {
        return 30;
    }

    if(cardValue == jack)
    {
        return 30;
    }

    if(cardValue == ace)
    {
        return 20;
    }

    if(cardValue == 9 || cardValue == 10 || cardValue == 11)
    {
        return 10;
    }

    return 5;
}
int chooseComputerCard(int hand[], int handSize,int topCard, int demandSuit,int pendingDraw, bool pendingSkip)
{int bestCard = -1;
int bestPoints = -1;
for(int i = 0; i < handSize; i++){
if (isLegalCard(hand[i], topCard, demandSuit, pendingDraw, pendingSkip)) {
    if(hand[i] == seven_of_hearts){
    return hand[i];}
int points = getCardPoints(hand[i]);

if(points > bestPoints)
    {bestPoints = points;
    bestCard = hand[i];}
 }
 }
 if(bestCard == -1){
        return 0;}

    return bestCard;
}

int chooseComputerSuit(int hand[], int handSize){
    int count[4] = {0, 0, 0, 0};
    for(int i = 0; i < handSize; i++){
        count[hand[i] / 13]++;}
    int bestSuit = spades;
    for(int s = 1; s < 4; s++){
        if(count[s] > count[bestSuit]){
            bestSuit = s;}}
    return bestSuit;
}


const int PLAYERS = 2;
const int DECK_SIZE = 52;
const int START_CARDS = 7;
const int MAX_HAND = 52;
const int LIMIT = 502;
const int NO_DEMAND = -1;
const int DRAW = 0;

void printSuitMenu()
{
    setColor(WHITE, BLACK);
    cout << "1. Spades   ";
    setColor(LIGHT_RED, BLACK);
    cout << "2. Hearts   3. Diamonds";
    setColor(WHITE, BLACK);
    cout << "   4. Clubs\n";
}

void printMessage(const string &msg)
{
    size_t i = 0;
    while (i < msg.length())
    {
    if (msg.compare(i, 6, "Hearts") == 0){
    setColor(LIGHT_RED, BLACK);
    cout<< "Hearts";
    setColor(WHITE, BLACK);
    i += 6;}
    else if (msg.compare(i, 8, "Diamonds") == 0){
    setColor(LIGHT_RED, BLACK);
    cout<< "Diamonds";
    setColor(WHITE, BLACK);
    i+= 8;}
    else
{cout << msg[i];
    i++;}}
}

void playGame(bool vsComputer)
{string names[PLAYERS];
    int colors[PLAYERS];
    bool isComputer[PLAYERS];
    clearScreen();
    setupPlayers(names, colors, isComputer, vsComputer);
    cin.ignore(1000, '\n');
    cout << "\nPlayers ready: ";
    setColor(colors[0], BLACK);
    cout << names[0];
    setColor(WHITE, BLACK);
    cout << " vs ";
    setColor(colors[1], BLACK);
    cout << names[1];
    setColor(WHITE, BLACK);
    cout << ". Press Enter to deal...";
    cin.ignore(1000, '\n');
    int totals[PLAYERS] = {0, 0};
    int roundNumber = 0;
    int startingPlayer = 0;
    while (totals[0] < LIMIT && totals[1] < LIMIT)
    {
        roundNumber++;
        int deck[DECK_SIZE];
        int deckSize = 0;
        createDeck(deck, deckSize);
        shuffleDeck(deck, deckSize);
        int discardPile[DECK_SIZE];
        int discardSize = 0;
        int hands[PLAYERS][MAX_HAND];
        int handSizes[PLAYERS] = {0, 0};
        for (int c = 0; c < START_CARDS; c++)
        {
            hands[0][handSizes[0]++] = drawCard(deck, deckSize, discardPile, discardSize);
            hands[1][handSizes[1]++] = drawCard(deck, deckSize, discardPile, discardSize);
        }
        int topCard = drawCard(deck, deckSize, discardPile, discardSize);
        discardPile[discardSize++] = topCard;
        int pendingDraw = 0;
        bool pendingSkip = false;
        int demandSuit = NO_DEMAND;
        int currentPlayer = startingPlayer;
        int roundWinner = -1;
        string lastMoveMsg = "";
        if (topCard == seven_of_hearts)
        {
            if (totals[0] < totals[1])
            {
                roundWinner = 0;
            }
            else if (totals[1] < totals[0])
            {
                roundWinner = 1;
            }
            else
            {
                roundWinner = startingPlayer;
            }
            lastMoveMsg = "Starting card was 7 of Hearts! Round ends at once.";
        }
        else if (topCard == ace_OF_spades)
        {
            pendingDraw = 5;
        }
        else if (getValue(topCard) == two)
        {
            pendingDraw = 2;
        }
        else if (getValue(topCard) == eight)
        {
            pendingSkip = true;
        }
        else if (getValue(topCard) == jack)
        {
            int chosenSuit = 0;
            if (isComputer[startingPlayer])
            {
                chosenSuit = chooseComputerSuit(hands[startingPlayer], handSizes[startingPlayer]);
            }
            else
            {
clearScreen();
setColor(WHITE, BLACK);
                cout<< "Starting card is a Jack! " << names[startingPlayer]<< ", choose a suit:\n";
    printSuitMenu();
    chosenSuit = readChoice(1, 4, "Enter suit (1-4): ") - 1;
    cin.ignore(1000, '\n');}
    demandSuit = chosenSuit;
    string suitName = (demandSuit == SPADES     ? "Spades": demandSuit == HEARTS   ? "Hearts": demandSuit == DIAMONDS ? "Diamonds": "Clubs");
    lastMoveMsg = names[startingPlayer] + " chose " + suitName + " on the starting Jack.";
    currentPlayer = 1 - startingPlayer;}
        while (roundWinner == -1){
    if (!vsComputer)
{clearScreen();
    setColor(WHITE, BLACK);
    printMessage(lastMoveMsg);
    cout<<"\n\n";
	cout<<"==================================================\n";
    cout<<"       Pass the computer to ";
    setColor(colors[currentPlayer], BLACK);
    cout<< names[currentPlayer] << "\n";
    setColor(WHITE, BLACK);
    cout<< "       ";
    setColor(colors[currentPlayer], BLACK);
    cout<< names[currentPlayer];
    setColor(WHITE, BLACK);
    cout<<", press Enter when you are ready...\n";
    cout<<"==================================================\n";
    cin.ignore(1000, '\n');}
    clearScreen();
    if (lastMoveMsg != "")
    {setColor(WHITE, BLACK);
    printMessage(lastMoveMsg);
    cout << "\n\n";
    }
        showScoreboard(names, colors, totals, handSizes, roundNumber, currentPlayer);
        showTopCard(topCard, deckSize, pendingDraw, pendingSkip, demandSuit);
        cout << endl;
        bool legal[MAX_HAND];
        int legalCount = 0;
        for (int i = 0; i < handSizes[currentPlayer]; i++){
        legal[i] = isLegalCard(hands[currentPlayer][i], topCard, demandSuit, pendingDraw,pendingSkip);
        if(legal[i]){
        legalCount++;}
            }
    if (pendingSkip && legalCount == 0)
    {lastMoveMsg = names[currentPlayer] + " has no 8 and is skipped.";
        pendingSkip = false;
    if(vsComputer && !isComputer[currentPlayer]){
    printMessage(lastMoveMsg);
        cout<<" Press Enter to continue...";
            cin.ignore(1000, '\n');}
        else if(vsComputer && isComputer[currentPlayer]){
        Sleep(1000);}
        currentPlayer = 1 - currentPlayer;
    continue;}
    int choice = 0;
    if(!isComputer[currentPlayer]){
    cout<< names[currentPlayer]<< "'s hand (green = can play, grey = cannot play)\n";
    printHand(hands[currentPlayer], handSizes[currentPlayer], legal);
        string turnPrompt ="Choose a card (1-" + to_string(handSizes[currentPlayer]) + ") or 0 to draw: ";
    int turnColor = WHITE;
    while (true){
    choice = readChoice(0, handSizes[currentPlayer], turnPrompt, turnColor);
        cin.ignore(1000, '\n');
        if (choice == DRAW || legal[choice - 1]){
                        break;}
    turnPrompt = "You cannot play " + cardName(hands[currentPlayer][choice - 1]) +" on " + cardName(topCard) + ". Choose again: ";
                    turnColor = LIGHT_RED;}}
            else{Sleep(1200);
    if (legalCount == 0){
    choice = DRAW;}
    else{
    int picked = chooseComputerCard(hands[currentPlayer], handSizes[currentPlayer],topCard, demandSuit, pendingDraw, pendingSkip);
    for (int i = 0; i < handSizes[currentPlayer]; i++){
        if (hands[currentPlayer][i] == picked){ choice = i + 1; }}}
            }
if(choice == DRAW){
    if (pendingSkip){
    pendingSkip = false;
    lastMoveMsg = names[currentPlayer] + " accepted the skip.";}
                else if (pendingDraw > 0){
    int drawnCount = 0;
    for(int d = 0; d < pendingDraw; d++){
        int card = drawCard(deck, deckSize, discardPile, discardSize);
    	if(card == -1){
            break;}
    hands[currentPlayer][handSizes[currentPlayer]++] = card;
    drawnCount++;}
	lastMoveMsg =
    names[currentPlayer] + " drew " + to_string(drawnCount) + " cards.";
    pendingDraw = 0;}
    else
    {int card = drawCard(deck, deckSize, discardPile, discardSize);
    if(card != -1){
    hands[currentPlayer][handSizes[currentPlayer]++] = card;lastMoveMsg = names[currentPlayer] + " drew a card.";}
    else{
lastMoveMsg =names[currentPlayer] + " tried to draw, but the draw pile is empty.";}}
    currentPlayer = 1 - currentPlayer;}
    else
{int cardIndex = choice - 1;
    int playedCard = hands[currentPlayer][cardIndex];
    for (int i = cardIndex; i < handSizes[currentPlayer] - 1; i++){
	hands[currentPlayer][i] = hands[currentPlayer][i + 1];}
    handSizes[currentPlayer]--;
    discardPile[discardSize++]=playedCard;
    topCard = playedCard;
    if(playedCard == seven_of_hearts){
    roundWinner = currentPlayer;
    lastMoveMsg = names[currentPlayer] + " played 7 of Hearts and wins Round " +to_string(roundNumber) + "!";
    break;
}
if (handSizes[currentPlayer] == 0){
roundWinner= currentPlayer;
applyCardEffect(playedCard, NO_DEMAND, pendingDraw, pendingSkip, demandSuit);
if(pendingDraw > 0){
int otherPlayer = 1 - roundWinner;
for (int d = 0; d < pendingDraw; d++)
    { int card = drawCard(deck, deckSize, discardPile, discardSize);
        if (card == -1)
{
break;}
hands[otherPlayer][handSizes[otherPlayer]++] = card;}
    pendingDraw = 0;}
    lastMoveMsg =
    names[currentPlayer] + " played the last card and wins the round!";
    break;
    }
    if (getValue(playedCard) == jack){
    int chosenSuit = 0;
    if(isComputer[currentPlayer]){chosenSuit =chooseComputerSuit(hands[currentPlayer], handSizes[currentPlayer]);
}
    else
{
cout<< "\nChoose next suit:\n";
printSuitMenu();
chosenSuit = readChoice(1, 4, "Enter suit (1-4): ") - 1;
    cin.ignore(1000, '\n');}
    applyCardEffect(playedCard, chosenSuit, pendingDraw, pendingSkip, demandSuit);
    string suitName = (chosenSuit == SPADES     ? "Spades": chosenSuit == HEARTS   ? "Hearts": chosenSuit == DIAMONDS ? "Diamonds": "Clubs");
                    lastMoveMsg =names[currentPlayer] + " played a Jack and chose " + suitName + ".";}
    else{applyCardEffect(playedCard, NO_DEMAND, pendingDraw, pendingSkip, demandSuit);
    if (getValue(playedCard) == two){
                        lastMoveMsg = names[currentPlayer] + " played a 2. " +names[1 - currentPlayer] + " must draw " +to_string(pendingDraw) + " cards or play a 2.";
                    }
else if (playedCard == ace_OF_spades){
    lastMoveMsg = names[currentPlayer] + " played Ace of Spades. " +names[1 - currentPlayer] +" must draw 5 cards or play an Ace.";}
	else if (getValue(playedCard) == eight){
    lastMoveMsg = names[currentPlayer] + " played an 8. " +names[1 - currentPlayer] + " is skipped.";}
    else{lastMoveMsg = names[currentPlayer] + " played a card.";}}
    currentPlayer = 1 - currentPlayer;}
    }
    int loser = 1 - roundWinner;
    int roundPenalty = 0;
    clearScreen();
    setColor(WHITE, BLACK);
    cout<< "==================================================\n";
    cout<< "                 ROUND " << roundNumber << " RESULT\n";
    cout<< "==================================================\n";
    printMessage(lastMoveMsg);
    cout<< "\n\n";
    cout<< "Cards left in " << names[loser] << "'s hand:\n";
    if(handSizes[loser] == 0){
cout<<"No cards left.\n\n";}
else
{
bool dummyLegal[MAX_HAND];
    for (int i = 0; i < handSizes[loser]; i++){
    dummyLegal[i] = false;
    roundPenalty += getCardPoints(hands[loser][i]);}
    printHand(hands[loser], handSizes[loser], dummyLegal);
    cout<< "Penalty added to " << names[loser] << ": " << roundPenalty << " points\n\n";}
    totals[loser] += roundPenalty;
    cout<< "  Player               This round       Total\n";
    for(int i = 0; i < PLAYERS; i++){
    setColor(colors[i], BLACK);
    cout<< "  " << names[i];
    int pad = 21 - (int)names[i].length();
    if(pad < 1){
    pad = 1;}
    for (int p = 0; p < pad; p++){
    cout<< ' ';}
    setColor(WHITE, BLACK);
    int thisRoundPts = (i == loser ? roundPenalty : 0);
    cout<<setw(10) << thisRoundPts << setw(12) << totals[i] << "\n";}
    startingPlayer = roundWinner;
	if(totals[0] >= LIMIT || totals[1] >= LIMIT){
    cout<<"\nPress Enter to see the final result...";
    cin.ignore(1000, '\n');
    break;}
cout<<"\nPress Enter to start Round " << (roundNumber + 1) << "...";
    cin.ignore(1000, '\n');}
    int gameWinner = (totals[0] >= LIMIT ? 1 : 0);
    int gameLoser = 1 - gameWinner;
    clearScreen();
    setColor(WHITE, BLACK);
    cout<< "\n==================================================\n";
    cout<< "                    GAME OVER                     \n";
    cout<< "==================================================\n";
    cout<< names[gameLoser] << " reached 502 points and is eliminated.\n\n";
    cout<< "Final standings:\n";
    cout<< "1st  ";
    setColor(colors[gameWinner], BLACK);
    cout << names[gameWinner];
    setColor(WHITE, BLACK);
    cout << "  total " << totals[gameWinner] << "\n";
    cout << "2nd  ";
    setColor(colors[gameLoser], BLACK);
    cout << names[gameLoser];
    setColor(WHITE, BLACK);
    cout << "  total " << totals[gameLoser] << "\n\n";
    if (!isComputer[gameWinner])
    {saveWinner(names[gameWinner], totals[gameWinner]);
	setColor(LIGHT_GREEN, BLACK);
    cout << names[gameWinner] << " won! Score saved to leaderboard.\n";}
    else
    {setColor(WHITE, BLACK);
        cout << "The Computer won, so the leaderboard is not changed.\n";}
    setColor(WHITE, BLACK);
    cout<<"\nPress Enter to return to the main menu...";
    cin.ignore(1000, '\n');}

int main(){ SetConsoleOutputCP(CP_UTF8);
    srand((unsigned)time(0));
    while (true){
	
clearScreen();
setColor(WHITE, BLACK);
cout<< "==================================================\n";
    cout<< "             WELCOME TO 502 CARD GAME             \n";
    cout<< "==================================================\n\n";
    cout<< "                   MAIN MENU                      \n";
    cout<< "--------------------------------------------------\n";
    cout<< "1.  Start New Game\n";
    cout<< "2.  Instructions\n";
    cout<< "3.  View Leaderboard\n";
    cout<< "4.  Exit\n";
    cout<< "--------------------------------------------------\n\n";
    int choice = readChoice(1, 4);
    cin.ignore(1000, '\n');
    if(choice == 1){
    clearScreen();
    setColor(WHITE, BLACK);
    cout<< "                 START NEW GAME                   \n";
    cout<< "--------------------------------------------------\n";
    cout<< "1.  Vs Player    (2 people share this computer)\n";
    cout<< "2.  Vs Computer  (you against the computer)\n\n";
    int mode = readChoice(1, 2);
    cin.ignore(1000, '\n');
    playGame(mode == 2);}
        else if(choice == 2){
    clearScreen();
    showInstructions();
    cout << "\nPress Enter to return to the Main Menu...";
    cin.ignore(1000, '\n');}
        else if (choice == 3){
    clearScreen();
    setColor(WHITE, BLACK);
    cout<< "==================================================\n";
    cout<< "      LEADERBOARD  (lowest total is best)         \n";
    cout<< "==================================================\n";
    showLeaderboard();
    cout<< "\nPress Enter to return to the main menu...";
    cin.ignore(1000, '\n');}
    else if (choice == 4){
          clearScreen();
    setColor(WHITE, BLACK);
    cout<< "Thank you for playing 502 Card Game! Goodbye.\n";
    break;}}
    return 0;}
