
/*
 * File: Blackjack.h
 * Programmer: Nathan Berry
 * Purpose: Declares the Card structure and Blackjack class
 */

#ifndef BLACKJACK_H
#define BLACKJACK_H

#include <iostream>
#include <iomanip>
#include <string>
#include <list>
#include <map>
#include <set>
#include <stack>
#include <queue>
#include <algorithm>
#include <random>
#include <ctime>
#include <sstream>

using namespace std;

// Store information about an individual playing card
struct Card
{
    string suit;
    string rank;
    int value;

    // Card constructors
    Card();
    Card(string cardSuit, string cardRank, int cardValue);
};

class Blackjack
{
private:

    // Store the player's money and current game status
    double balance;
    double bet;
    bool gameOver;
    bool wasSplit;

    // Store the deck and the hands currently being played
    list<Card> deck;
    list<list<Card>> playerHands;
    list<Card> dealerHand;
    list<double> handBets;

    // Store card values and game history
    map<string, int> cardValues;
    set<string> cardsSeen;
    stack<string> roundHistory;
    queue<string> roundResults;

    // Generate random card order
    mt19937 randomEngine;

    // Set up and manage the deck
    void initializeCardValues();
    void createDeck();
    void shuffleDeck();
    Card drawCard();

    // Calculate and check hand values
    int calculateHandValue(const list<Card>& hand) const;
    bool isBust(const list<Card>& hand) const;
    bool isBlackjack(const list<Card>& hand) const;

    // Manage player and dealer hands
    void resetHands();
    void dealInitialCards();
    void splitHand();
    void playerTurn(list<Card>& hand, int handNumber);
    void dealerTurn();

    // Run a round and determine its results
    void playRound();
    void determineWinner();
    void recordResult(const string& result);

    // Display game information
    void displayCard(const Card& card) const;
    void displayHand(const list<Card>& hand, const string& title) const;
    void displayHands() const;
    void displayDeck() const;
    void displayMenu() const;
    void displayBalance() const;
    void displayHistory() const;
    void displayResults() const;
    void searchDeck();

    // Handle player input and betting
    string getInput(const string& prompt);
    bool validateBet();

public:

    // Create and start the Blackjack game
    Blackjack();
    void runGame();
};

#endif
