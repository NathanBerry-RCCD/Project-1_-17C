
/*
 * File: Blackjack.cpp
 * Programmer: Nathan Berry
 * Purpose: Contains the functions for the Blackjack game
 */

#include "Blackjack.h"

 // Compare cards by their numerical values when sorting
struct CompareCards
{
    bool operator()(const Card& first, const Card& second) const
    {
        return first.value < second.value;
    }
};

// Initialize an empty card
Card::Card()
{
    suit = "";
    rank = "";
    value = 0;
}

// Initialize a card with its suit, rank, and value
Card::Card(string cardSuit, string cardRank, int cardValue)
{
    suit = cardSuit;
    rank = cardRank;
    value = cardValue;
}

// Initialize the game balance and random number generator
Blackjack::Blackjack()
{
    balance = 500.00;
    bet = 0.00;
    gameOver = false;
    wasSplit = false;

    // Seed the random number generator
    randomEngine.seed(static_cast<unsigned int>(time(0)));

    // Set up and shuffle the deck
    initializeCardValues();
    createDeck();
    shuffleDeck();
}

// Assign numerical values to each card rank
void Blackjack::initializeCardValues()
{
    cardValues["Ace"] = 11;
    cardValues["2"] = 2;
    cardValues["3"] = 3;
    cardValues["4"] = 4;
    cardValues["5"] = 5;
    cardValues["6"] = 6;
    cardValues["7"] = 7;
    cardValues["8"] = 8;
    cardValues["9"] = 9;
    cardValues["10"] = 10;
    cardValues["Jack"] = 10;
    cardValues["Queen"] = 10;
    cardValues["King"] = 10;
}

// Create a standard deck containing 52 cards
void Blackjack::createDeck()
{
    deck.clear();

    // Store the four card suits
    string suits[] = { "Hearts", "Diamonds", "Clubs", "Spades" };

    // Store the thirteen card ranks
    string ranks[] =
    {
        "Ace", "2", "3", "4", "5", "6", "7",
        "8", "9", "10", "Jack", "Queen", "King"
    };

    // Create every combination of suit and rank
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 13; j++)
        {
            deck.push_back(Card(suits[i], ranks[j], cardValues[ranks[j]]));
        }
    }
}

// Shuffle
void Blackjack::shuffleDeck()
{
    // Recreate the deck if no cards remain
    if (deck.empty())
    {
        createDeck();
    }

    Card temporaryDeck[52];
    int count = 0;

    // Copy the cards from the list into an array
    for (list<Card>::iterator it = deck.begin(); it != deck.end(); ++it)
    {
        temporaryDeck[count] = *it;
        count++;
    }

    // Shuffle
    shuffle(temporaryDeck, temporaryDeck + count, randomEngine);

    // Copy the shuffled cards back into the list
    deck.clear();

    for (int i = 0; i < count; i++)
    {
        deck.push_back(temporaryDeck[i]);
    }

    cout << "\nThe deck has been shuffled.\n";
}

// Remove and return the next card from the deck
Card Blackjack::drawCard()
{
    // Create and shuffle a new deck when nnneeded
    if (deck.empty())
    {
        createDeck();
        shuffleDeck();
    }

    // Get the first card and remove it from the deck
    Card drawnCard = deck.front();
    deck.pop_front();

    // Record the card in the set of dealt cards
    cardsSeen.insert(drawnCard.rank + " of " + drawnCard.suit);

    return drawnCard;
}

// Calculate the total value of a hand
int Blackjack::calculateHandValue(const list<Card>& hand) const
{
    int total = 0;
    int aces = 0;

    // Add the values of all cards in the hand
    for (list<Card>::const_iterator it = hand.begin(); it != hand.end(); ++it)
    {
        total += it->value;

        // Keep track of Aces so their values can be adjusted
        if (it->rank == "Ace")
        {
            aces++;
        }
    }

    // Change Aces from 11 to 1 when the hand exceeds 21
    while (total > 21 && aces > 0)
    {
        total -= 10;
        aces--;
    }

    return total;
}

// Check whether a hand has exceeded 21
bool Blackjack::isBust(const list<Card>& hand) const
{
    return calculateHandValue(hand) > 21;
}

// Check whether a hand has a Blackjack
bool Blackjack::isBlackjack(const list<Card>& hand) const
{
    return hand.size() == 2 && calculateHandValue(hand) == 21;
}

// Clear the hands before starting another round
void Blackjack::resetHands()
{
    playerHands.clear();
    dealerHand.clear();
    handBets.clear();

    wasSplit = false;
}

// Deal two cards to the player and dealer
void Blackjack::dealInitialCards()
{
    list<Card> firstHand;

    firstHand.push_back(drawCard());
    dealerHand.push_back(drawCard());

    firstHand.push_back(drawCard());
    dealerHand.push_back(drawCard());

    // Store the player's first hand and its bet
    playerHands.push_back(firstHand);
    handBets.push_back(bet);
}

// Divide the player's matching pair into two hands
void Blackjack::splitHand()
{
    // Splitting requires exactly two cards
    if (playerHands.front().size() != 2)
    {
        return;
    }

    Card firstCard = playerHands.front().front();
    Card secondCard = playerHands.front().back();

    // Both cards must have the same rank
    if (firstCard.rank != secondCard.rank)
    {
        return;
    }

    // Check whether the player can afford another bet
    if (balance < bet)
    {
        cout << "\nYou do not have enough money to split.\n";
        return;
    }

    // Ask the player whether they want to split
    string choice = getInput("\nWould you like to split? (Y/N): ");

    if (choice != "Y" && choice != "y")
    {
        return;
    }

    // Remove the second card from the original hand
    playerHands.front().pop_back();

    // Create the second hand using the removed card
    list<Card> secondHand;
    secondHand.push_back(secondCard);

    // Draw one additional card for each hand
    playerHands.front().push_back(drawCard());
    secondHand.push_back(drawCard());

    // Store the second hand
    playerHands.push_back(secondHand);

    // Deduct the additional bet
    balance -= bet;
    handBets.push_back(bet);

    wasSplit = true;

    cout << "\nYour hand has been split into two hands.\n";
    displayHands();
}

// Display the rank and suit of a card
void Blackjack::displayCard(const Card& card) const
{
    cout << card.rank << " of " << card.suit;
}

// Display all cards and the total value of a hand
void Blackjack::displayHand(const list<Card>& hand, const string& title) const
{
    cout << "\n" << title << ":\n";

    // Display each card in the hand
    for (list<Card>::const_iterator it = hand.begin(); it != hand.end(); ++it)
    {
        displayCard(*it);
        cout << endl;
    }

    // Display the calculated hand value
    cout << "Total: " << calculateHandValue(hand) << endl;
}

// Display all player hands and the dealer hand
void Blackjack::displayHands() const
{
    int handNumber = 1;

    // Display each player hand
    for (list<list<Card>>::const_iterator it = playerHands.begin();
        it != playerHands.end(); ++it)
    {
        displayHand(*it, "Player Hand " + to_string(handNumber));
        handNumber++;
    }

    // Display the dealer hand when cards are available
    if (!dealerHand.empty())
    {
        displayHand(dealerHand, "Dealer Hand");
    }
}

// Display the remaining cards in sorted order
void Blackjack::displayDeck() const
{
    if (deck.empty())
    {
        cout << "\nThe deck is empty.\n";
        return;
    }

    Card sortedDeck[52];
    int count = 0;

    // Copy the remaining cards into an array
    for (list<Card>::const_iterator it = deck.begin(); it != deck.end(); ++it)
    {
        sortedDeck[count] = *it;
        count++;
    }

    // Sort the cards by their numerical values
    sort(sortedDeck, sortedDeck + count, CompareCards());

    cout << "\nRemaining Cards: " << count << endl;
    cout << "Different cards dealt so far: " << cardsSeen.size() << endl;

    // Display the sorted cards
    for (int i = 0; i < count; i++)
    {
        displayCard(sortedDeck[i]);
        cout << " (Value: " << sortedDeck[i].value << ")" << endl;
    }
}

// Display round history with the newest result first
void Blackjack::displayHistory() const
{
    if (roundHistory.empty())
    {
        cout << "\nNo rounds have been played yet.\n";
        return;
    }

    // Copy the stack so the original history is preserved
    stack<string> historyCopy = roundHistory;

    cout << "\nRound History (newest first):\n";

    // Display and remove entries from the copied stack
    while (!historyCopy.empty())
    {
        cout << historyCopy.top() << endl;
        historyCopy.pop();
    }
}

// Display round results in chronological order
void Blackjack::displayResults() const
{
    if (roundResults.empty())
    {
        cout << "\nNo round results have been recorded yet.\n";
        return;
    }

    // Copy the queue so the original results are preserved
    queue<string> resultsCopy = roundResults;

    cout << "\nRound Results (oldest first):\n";

    // Display and remove entries from the copied queue
    while (!resultsCopy.empty())
    {
        cout << resultsCopy.front() << endl;
        resultsCopy.pop();
    }
}

// Search the remaining deck for a requested card rank
void Blackjack::searchDeck()
{
    string requestedRank;

    cout << "\nEnter a card rank (Ace, 2-10, Jack, Queen, King): ";
    getline(cin, requestedRank);

    list<string> ranks;

    // Copy the ranks from the remaining deck
    for (list<Card>::const_iterator it = deck.begin(); it != deck.end(); ++it)
    {
        ranks.push_back(it->rank);
    }

    // Search for the requested rank
    list<string>::iterator found = find(ranks.begin(), ranks.end(), requestedRank);

    if (found != ranks.end())
    {
        cout << "\nThat card rank is in the remaining deck.\n";
    }
    else
    {
        cout << "\nThat card rank is not in the remaining deck.\n";
    }
}

// Display the player's current money
void Blackjack::displayBalance() const
{
    cout << fixed << setprecision(2);
    cout << "\nCurrent Balance: $" << balance << endl;
}

// Display the available game options
void Blackjack::displayMenu() const
{
    cout << "\n========== BLACKJACK ==========\n";
    cout << "1. Play a round\n";
    cout << "2. Display remaining deck\n";
    cout << "3. Shuffle deck\n";
    cout << "4. Display current hands\n";
    cout << "5. Display round history (stack)\n";
    cout << "6. Display round results (queue)\n";
    cout << "7. Search for a card rank\n";
    cout << "8. Quit\n";
    cout << "===============================\n";
}

// Display a prompt and return the player's input
string Blackjack::getInput(const string& prompt)
{
    string input;

    cout << prompt;
    getline(cin, input);

    return input;
}

// Check whether the player's bet is valid
bool Blackjack::validateBet()
{
    string input;
    double amount;
    char extra;

    while (true)
    {
        input = getInput("\nEnter your bet: $");
        stringstream stream(input);

        // Check that the input contains only a valid number
        if (stream >> amount && !(stream >> extra))
        {
            if (amount >= 1.00 && amount <= balance)
            {
                bet = amount;
                return true;
            }
        }

        cout << "Invalid bet. Enter an amount from $1.00 through your balance.\n";
    }
}

// Handle the player's turn for one hand
void Blackjack::playerTurn(list<Card>& hand, int handNumber)
{
    // Continue until the player stands, busts, or reaches 21
    while (!isBust(hand) && calculateHandValue(hand) < 21)
    {
        displayHand(hand, "Player Hand " + to_string(handNumber));

        string choice = getInput("\nHit or stand? (H/S): ");

        if (choice == "H" || choice == "h")
        {
            // Draw another card and add it to the current hand
            Card newCard = drawCard();

            cout << "\nYou drew: ";
            displayCard(newCard);
            cout << endl;

            hand.push_back(newCard);
        }
        else if (choice == "S" || choice == "s")
        {
            cout << "\nYou stand on Hand " << handNumber << ".\n";
            break;
        }
        else
        {
            cout << "Please enter H or S.\n";
        }
    }

    // Display the result if the hand exceeds 21
    if (isBust(hand))
    {
        cout << "\nHand " << handNumber << " busted!\n";
    }
    else if (calculateHandValue(hand) == 21)
    {
        cout << "\nHand " << handNumber << " has 21.\n";
    }
}

// Play the dealer's turn
void Blackjack::dealerTurn()
{
    displayHand(dealerHand, "Dealer Hand");

    // Dealer draws cards until reaching at least 17
    while (calculateHandValue(dealerHand) < 17)
    {
        cout << "\nDealer hits.\n";

        Card newCard = drawCard();
        dealerHand.push_back(newCard);

        cout << "Dealer drew: ";
        displayCard(newCard);
        cout << endl;
    }

    cout << "\nDealer stands.\n";
    displayHand(dealerHand, "Dealer Hand");

    if (isBust(dealerHand))
    {
        cout << "Dealer busted!\n";
    }
}

// Store a result in both history containers
void Blackjack::recordResult(const string& result)
{
    // The stack stores the newest result at the top
    roundHistory.push(result);

    // The queue stores results in chronological order
    roundResults.push(result);
}

// Compare each player hand against the dealer's hand
void Blackjack::determineWinner()
{
    int dealerTotal = calculateHandValue(dealerHand);
    bool dealerNatural = isBlackjack(dealerHand);

    cout << "\n========== RESULTS ==========\n";
    displayHand(dealerHand, "Dealer Hand");

    // Create iterators for the player hands and their bets
    list<list<Card>>::iterator handIt = playerHands.begin();
    list<double>::iterator betIt = handBets.begin();

    int handNumber = 1;

    // Process each player hand separately
    while (handIt != playerHands.end() && betIt != handBets.end())
    {
        int playerTotal = calculateHandValue(*handIt);
        double currentBet = *betIt;
        string result;

        displayHand(*handIt, "Player Hand " + to_string(handNumber));

        // A hand created by splitting cannot receive natural Blackjack payout
        bool thisHandNatural = !wasSplit && isBlackjack(*handIt);

        // Both player and dealer have natural Blackjack
        if (thisHandNatural && dealerNatural)
        {
            result = "Hand " + to_string(handNumber) + ": Push (both have Blackjack).";
            balance += currentBet;
        }
        // Dealer has natural Blackjack
        else if (dealerNatural)
        {
            result = "Hand " + to_string(handNumber) + ": Lost to dealer Blackjack.";
        }
        // Player has natural Blackjack
        else if (thisHandNatural)
        {
            result = "Hand " + to_string(handNumber) + ": Won with natural Blackjack.";
            balance += currentBet * 2.5;
        }
        // Player hand exceeds 21
        else if (playerTotal > 21)
        {
            result = "Hand " + to_string(handNumber) + ": Player busted and lost.";
        }
        // Dealer busts or player has a higher total
        else if (dealerTotal > 21 || playerTotal > dealerTotal)
        {
            result = "Hand " + to_string(handNumber) + ": Player won.";
            balance += currentBet * 2;
        }
        // Dealer has a higher total
        else if (playerTotal < dealerTotal)
        {
            result = "Hand " + to_string(handNumber) + ": Dealer won.";
        }
        // Both hands have the same value
        else
        {
            result = "Hand " + to_string(handNumber) + ": Push (tie).";
            balance += currentBet;
        }

        // Display and save the result
        cout << result << endl;
        recordResult(result);

        // Move to the next hand and bet
        ++handIt;
        ++betIt;
        ++handNumber;
    }

    displayBalance();
}

// Run one complete round of Blackjack
void Blackjack::playRound()
{
    if (balance < 1.00)
    {
        cout << "\nYou do not have enough money to play.\n";
        gameOver = true;
        return;
    }

    // Prepare for a new round
    resetHands();
    displayBalance();

    // Get a valid bet before dealing cards
    if (!validateBet())
    {
        return;
    }

    // Deduct the original bet
    balance -= bet;

    // Deal the initial cards
    dealInitialCards();

    cout << "\nYour initial hand:\n";
    displayHand(playerHands.front(), "Player");

    // Show the dealer's first card
    cout << "\nDealer's visible card:\n";
    displayCard(dealerHand.front());
    cout << "\nSecond card is hidden.\n";

    // Check whether the dealer has natural Blackjack
    bool dealerNatural = isBlackjack(dealerHand);

    // Offer splitting when the player has a matching pair
    if (!dealerNatural &&
        playerHands.front().front().rank == playerHands.front().back().rank)
    {
        splitHand();
    }

    // Check for natural Blackjack before the player takes a turn
    bool playerNatural = !wasSplit && isBlackjack(playerHands.front());

    // Play each hand separately when neither side has natural Blackjack
    if (!dealerNatural && !playerNatural)
    {
        int handNumber = 1;

        for (list<list<Card>>::iterator it = playerHands.begin();
            it != playerHands.end(); ++it)
        {
            playerTurn(*it, handNumber);
            handNumber++;
        }
    }

    // Check whether at least one player hand is still active
    bool playerHasLiveHand = false;

    for (list<list<Card>>::iterator it = playerHands.begin();
        it != playerHands.end(); ++it)
    {
        if (!isBust(*it))
        {
            playerHasLiveHand = true;
        }
    }

    // Dealer plays once after the player finishes
    if (!dealerNatural && !playerNatural && playerHasLiveHand)
    {
        dealerTurn();
    }

    // Determine the results and update the player's balance
    determineWinner();

    // End the game if the player cannot place another bet
    if (balance < 1.00)
    {
        cout << "\nYou have less than $1.00 remaining.\n";
        gameOver = true;
    }
}

// Run the main game menu until the player quits
void Blackjack::runGame()
{
    cout << "Welcome to Blackjack!\n";
    cout << "Starting Balance: $500.00\n";

    while (!gameOver)
    {
        displayMenu();

        string choice = getInput("\nSelect an option: ");

        // Start a new round
        if (choice == "1")
        {
            playRound();
        }
        // Display the remaining cards
        else if (choice == "2")
        {
            displayDeck();
        }
        // Shuffle the remaining deck
        else if (choice == "3")
        {
            shuffleDeck();
        }
        // Display the current hands
        else if (choice == "4")
        {
            displayHands();
        }
        // Display the stack history
        else if (choice == "5")
        {
            displayHistory();
        }
        // Display the queue results
        else if (choice == "6")
        {
            displayResults();
        }
        // Search the remaining deck
        else if (choice == "7")
        {
            searchDeck();
        }
        // Exit the game
        else if (choice == "8")
        {
            gameOver = true;
        }
        else
        {
            cout << "\nInvalid menu selection.\n";
        }
    }

    cout << "\nThanks for playing Blackjack!\n";
    displayBalance();
}
