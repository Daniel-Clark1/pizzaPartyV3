// This is made by Daniel Clark
// no ai was used for this program
// The purpose of this program is to make a pizza order and find out what place is cheapest
// and the budget and the coupon percentage of the order as well

#include <iostream>
#include <iomanip> // fixed
#include <cmath> // ceil()
using namespace std;

const double NUM_SLICES = 8.0; // per pizza
const double GST = 0.05;

// PROTOTYPES
void printBanner();
int calcSlicesNeeded(int guests, int slicesPerGuest);
int calcPizzasNeeded(int slicesNeeded);
double calcSubtotal(int pizzas, double pricePerPizza);
double calcGst(double subtotal);
double calcCostPerGuest(double total, int guests);
int findCheapest(double quotes[]);
double calcAverageQuote(double quotes[]);
void printQuotes(string shops[], double quotes[]);
void applyCoupon(double &subtotal, double couponPercent);
bool isWithinBudget(double total, double budget);


// MAIN CODE
int main()
{
    string partyName;
    int guests;
    int slicesPerGuest;
    double pricePerPizza;
    int slicesNeeded;
    int totalPizza = 0;
    double subtotal = 0.0;
    double total = 0.0;
    double guestTotal = 0.0;
    double gst = 0.0;
    int cheapest = 0;
    double averageQuote = 0.0;
    double budget = 0.0;
    int couponPercent;



    cout << fixed << setprecision (2);

    cout << "What is the name for the party?";
    getline(cin, partyName);
    cout << "How many people are going to attend?";
    cin >> guests;
    cout << "How many slices of pizza per guest?";
    cin >> slicesPerGuest;


    string shops[] = {"Slice Haven", "Oven Fresh", "Crust Corner"};
    double quotes[3];
    cout << "Enter the quote for " << shops[0] << " $";
    cin >> quotes[0];
    cout << "Enter the quote for " << shops[1] << " $";
    cin >> quotes[1];
    cout << "Enter the quote for " << shops[2] << " $";
    cin >> quotes[2];


    cout << "How much % is your coupon for? (% off, 0 if none):";
    cin >> couponPercent;

    cout << "What is your budget for the order?";
    cin >> budget;





    cheapest = findCheapest(quotes);

    pricePerPizza = quotes[cheapest];
    subtotal = calcSubtotal(totalPizza, quotes[cheapest]);

    slicesNeeded = calcSlicesNeeded(guests,slicesPerGuest);

    totalPizza = calcPizzasNeeded(slicesNeeded);

    subtotal = calcSubtotal(totalPizza, pricePerPizza);


    averageQuote = calcAverageQuote(quotes);


    printBanner();


    cout << "Party:           " << partyName << endl;
    cout << "Guests:          " << guests << endl;
    cout << "Slices needed:   " << slicesNeeded << endl;
    cout << "Pizzas to order: " << totalPizza << endl;
    cout << "-------------------------------------" <<  endl;
    // new stuff for V3

    printQuotes(shops, quotes);


    cout << "Average quote:   $" << averageQuote << endl;
    cout << "Cheapest Shop:   " << shops[cheapest] << endl;
    cout << "-------------------------------------" <<  endl;
    cout << "Subtotal:        $" << subtotal << endl;

    applyCoupon(subtotal,couponPercent);
    cout << "After coupon:    $" << subtotal << endl;

    gst = calcGst(subtotal);

    total = subtotal + gst;

    guestTotal = calcCostPerGuest(total, guests);


    cout << "GST (5%):        $" << gst << endl;
    cout << "Total:           $" << total << endl;
    cout << "Per guest:       $" << guestTotal << endl;
    cout << "-------------------------------------" << endl;

    cout << "Budget:          $" << budget << endl;
    cout << "Within Budget?   ";
    if (isWithinBudget(total, budget))
    {
        cout << "YES" << endl;
    } else
    {
        cout << "NO make more money" << endl;
    }

    cout << "=====================================";



    return 0;
}

// FUNCTION DEFINITION

//PURPOSE: prints a banner for the pizza order
//INPUTS none
//OUTPUTS Prints the three-line banner at the top of the receipt
void printBanner()
{
    cout << "=====================================" << endl;
    cout << "        PIZZA PARTY PLANNER" << endl;
    cout << "=====================================" << endl;
}

//PURPOSE: calculates the slices of pizza needed
//INPUTS   guests - the number of guests
//         slicesPerGuest - the number of slices per guest
//OUTPUTS: returns the total number of slices needed for the party
int calcSlicesNeeded(int guests, int slicesPerGuest)
{
    return guests * slicesPerGuest;
}

//PURPOSE - calculates the pizzas needed
//INPUTS - slicesNeeded - the number of total slices needed
//OUTPUTS - returns the whole pizzas to order, rounded up
int calcPizzasNeeded(int slicesNeeded)
{

    return ceil(slicesNeeded/NUM_SLICES);
}

//PURPOSE - calculates the subtotal
//INPUTS - pizzas - the number of pizzas for the order
//        pricePerPizza - the price per pizza for the order
//OUTPUTS - returns the cost before tax
double calcSubtotal(int totalPizza, double pricePerPizza)
{
    return totalPizza * pricePerPizza;
}

//PURPOSE - find the cost of gst of the order
//INPUTS - subtotal - the subtotal of the order without gst
//OUTPUTS - returns the GST (5%) on a subtotal
double calcGst(double subtotal)
{
    return subtotal * GST;
}

//PURPOSE calculates the cost per guest
//INPUTS total - the total price of the order
//       guests - the number of guests attending
//OUTPUTS - returns each guest’s share of the total
double calcCostPerGuest(double total, int guests)
{
    return total / guests;
}

//PURPOSE - find the cheapest pizza quote
//INPUTS - quotes - the quotes of each pizza place
//OUTPUTS - RETURNS the INDEX of the cheapest quote (0,
// 1, or 2).

int findCheapest(double quotes[3])
{
    int cheapest = 0;

    if (quotes[1] < quotes[0])
    {
        cheapest = 1;
    }

    if (quotes[2] < quotes[cheapest])
    {
        cheapest = 2;
    }

    return cheapest;

}

//PURPOSE - find the average price of the quotes
//INPUTS - quotes - the quotes of the pizza place
//OUTPUTS - RETURNS the average of the three quotes
double calcAverageQuote(double quotes[3])
{
return (quotes[0] + quotes[1] + quotes[2]) / 3;
}


//PURPOSE - print the quotes of each of the shops
//INPUTS - shops - the pizza shop name
//        quotes - the quotes of the pizza shop
//OUTPUTS - PRINTS each shop’s name and quote. Use printMoneyLine for each one
void printQuotes(string shops[3], double quotes[3])
{
    cout  << shops[0] << ":     $" << quotes[0] << endl;
    cout  << shops[1] << ":      $" << quotes[1] << endl;
    cout  << shops[2] << ":    $" << quotes[2] << endl;
}

//PURPOSE - apply the coupon discount
//INPUTS - &subtotal - the subtotal
//         couponPercent - the percent of the coupon
//OUTPUTS - TAKES the coupon percentage off the subtotal, in place.
void applyCoupon(double &subtotal, double couponPercent)
{
double couponReduction = 0.0;
    couponReduction = (couponPercent / 100) * subtotal;
    subtotal = subtotal - couponReduction;
}


//PURPOSE - finds out if the price is within the budget
//INPUTS - total - the total price
//        budget - the budget for the order
//OUTPUTS - RETURNS true if the total is no more than the budget
bool isWithinBudget(double total, double budget)
{
    if (total <= budget)
    {
        return true;
    }
    if (total > budget)
    {
        return false;
    }
}