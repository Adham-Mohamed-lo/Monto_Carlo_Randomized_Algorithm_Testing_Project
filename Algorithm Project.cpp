#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>

using namespace std;
long M_PI = 3.14159265358979323846;

//Jimmy
double estimate_pi(int num_samples) {

    int inside_circle = 0;  
    srand(time(0)); 

    for (int i = 0; i < num_samples; ++i) {  
      
        double x = 2.0 * (rand() / static_cast<double>(RAND_MAX)) - 1.0;
        double y = 2.0 * (rand() / static_cast<double>(RAND_MAX)) - 1.0;
        
        if (x * x + y * y <= 1.0) {  
            inside_circle++;
        }
    }
   
    return (4.0 * inside_circle) / num_samples; 
}

//Noor
int rollDice() {
    return rand() % 6 + 1;
}
double estimateExpectedDiceValue(int numRolls) {
    double sumOfSums = 0.0;

    for (int i = 0; i < numRolls; ++i) {
        int dice1 = rollDice();
        int dice2 = rollDice();
        int sum = dice1 + dice2;

        sumOfSums += sum;
    }
    return sumOfSums / numRolls;
}

//Yassin
double calculateExpectedTime(double lifeguardPosition, double swimmerPosition, double lifeguardSpeed, double swimmerSpeed) {
    double timeToReach = abs(swimmerPosition - lifeguardPosition) / lifeguardSpeed;

    double timeToReturn = swimmerPosition / swimmerSpeed;

    return timeToReach + timeToReturn;
}
double getRandomDouble(double min, double max) {
    return min + static_cast<double>(rand()) / static_cast<double>(RAND_MAX / (max - min));
}
double findOptimalPosition(double beachLength, double lifeguardSpeed, double swimmerSpeed, int numSamples) {
    double optimalPosition = 0.0;
    double minExpectedTime = numeric_limits<double>::max();
 
    srand(static_cast<unsigned int>(time(nullptr)));

    for (int i = 0; i < numSamples; ++i) {
        double lifeguardPosition = getRandomDouble(0.0, beachLength);
        double swimmerPosition = getRandomDouble(0.0, beachLength);
        double expectedTime = calculateExpectedTime(lifeguardPosition, swimmerPosition, lifeguardSpeed, swimmerSpeed);

        
        if (expectedTime < minExpectedTime) {
            minExpectedTime = expectedTime;
            optimalPosition = lifeguardPosition;
        }
    }

    return optimalPosition;
}

//Adham
double random_double() {
    return static_cast<double>(rand()) / static_cast<double>(RAND_MAX);
}
double buffon_needle(int trials, double L, double d) { 
    int crosses = 0;

    for (int i = 0; i < trials; ++i) {
        double y = random_double() * (d / 2);
        double theta = random_double() * M_PI;
        if (y <= (L / 2) * sin(theta)) {
            crosses++;
        }
    }

    return static_cast<double>(crosses) / static_cast<double>(trials);
}

int main() {
    int num_samples = 1000000;

    //noor
    cout << "Noor problem" << endl;

    srand(static_cast<unsigned>(time(0)));
    double expectedValue = estimateExpectedDiceValue(num_samples);

    cout << "Estimated Expected Value of the Sum of Two Dice Rolls is: " << expectedValue << endl << endl;

    //mohamed "jimmy"
    cout << "Mohamed problem" << endl;

    double pi_estimate = estimate_pi(num_samples);
    cout << "Estimated value of PI with " << num_samples << " samples: " << pi_estimate << endl << endl;

    //yassin
    cout << "Yassin problem" << endl;

    double beachLength = 100.0;
    double lifeguardSpeed = 5.0;
    double swimmerSpeed = 2.0;

    double optimalPosition = findOptimalPosition(beachLength, lifeguardSpeed, swimmerSpeed, num_samples);

    cout << "Optimal lifeguard position: " << optimalPosition << endl << endl;


    //adham
    cout << "Adham problem" << endl;

    srand(static_cast<unsigned>(time(0)));

    double L = 1.0;
    double d = 2.0;
    double probability = buffon_needle(num_samples, L, d);

    cout << "Estimated probability of crossing a line: " << probability << endl;
    cout << "Expected value of PI: " << (2 * L) / (probability * d) << endl;
}





