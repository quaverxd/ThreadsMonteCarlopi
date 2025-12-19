#include <chrono>
#include <iostream>
#include <random>
#include <thread>

void monteCarloPi(int numberOfTrials, int* hits) {
    std::random_device rd {};
    std::default_random_engine engine {rd()};
    std::uniform_real_distribution<double> darts{0.0, 1.0};
    int hitCount = 0;
    for(int i = 0; i < numberOfTrials; ++i){
        double dartX {darts(engine)};
        double dartY {darts(engine)};

        // The distance formula tells us how far the dart is from the origin.
        double distance {std::sqrt(dartX * dartX + dartY * dartY)};
        if (distance <= 1.0) {
            ++hitCount;
        }
    }
    *hits = hitCount; //Stores amount of hits in each thread into the pointer
    
    // Edit this function so it becomes a LOOP of "numberOfTrials" (this is "N") iterations.
    // Count how many iterations are a HIT (this is "X").
    // After the loop, solve X = N * PI / 4 for PI.
    // Print your estimate of PI.

    // IMPORTANT: DO NOT MOVE the first 3 lines of this function into your loop.
    // You do not want to create a random_device, default_random_engine, or
    // uniform_real_distibution *in each loop*; you want to make them once,
    // and use them in the loop.

}

int main()
{
    auto start{ std::chrono::high_resolution_clock::now()};
    //Setting trials for each thread
    int trials = 5000000;
    //Integers stored in dynamic memory for hit counters
    int* hit1 = new int(0);
    int* hit2 = new int(0);
    int* hit3 = new int(0);
    int* hit4 = new int(0);
    //Creating 4 threads
    std::thread t1(monteCarloPi, trials, hit1);
    std::thread t2(monteCarloPi, trials, hit2);
    std::thread t3(monteCarloPi, trials, hit3);
    std::thread t4(monteCarloPi, trials, hit4);
    //Joining all Threads
    t1.join();
    t2.join();
    t3.join();
    t4.join();
    //Combining Results and estimating pi
    int totalHits = *hit1 + *hit2 + *hit3 + *hit4;
    double piEstimate = 4.0 * totalHits / (4.0 * trials);
    std::cout << piEstimate << std::endl;
    //Free dynamic memory
    delete hit1;
    delete hit2;
    delete hit3;
    delete hit4;

    auto end {std::chrono::high_resolution_clock::now()};

    // Print how long the simulation took.
    auto duration {end - start};
    std::cout << "Simulation took "
              << std::chrono::duration_cast<std::chrono::milliseconds>(duration).count()
              << " milliseconds" << std::endl;
    return 0;
}

//WITHOUT THREADS 
//3.14206
//Simulation took 4488 milliseconds

//WITH THREADS
//3.14117
//Simulation took 1249 milliseconds