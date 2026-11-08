/***************************************************************/
/*                                                             */
/* lizard.cpp                                                  */
/*                                                             */
/* To compile, you need all the files listed below             */
/*   lizard.cpp                                                */
/*                                                             */
/* Be sure to use the -lpthread option for the compile command */
/*   g++ -g -Wall -std=c++11 lizard.cpp -o lizard -pthread     */
/*                                                             */
/* Execute with the -d command-line option to enable debugging */
/* output.  For example,                                       */
/*   ./lizard -d                                               */
/*                                                             */
/***************************************************************/

#include <iostream>

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <semaphore.h>
#include <cerrno>
#include <ctime>


using namespace std;

/*
 * This is a stub file.  It contains very little code and what
 * it does contain may need to be altered or removed.  It is
 * only provided for a starting point.
 *
 * The comments are probably useful.
 */


/*
 * Define "constant" values here
 */

/*
 * Make this 1 to check for lizards travelling in both directions
 * Leave it 0 to allow bidirectional travel
 */
#define UNIDIRECTIONAL       0
#if UNIDIRECTIONAL
#error
#endif
/*
 * Set this to the number of seconds you want the lizard world to
 * be simulated.  
 * Try 30 for development and 120 for more thorough testing.
 */
#define WORLDEND             180

/*
 * Number of lizard threads to create
 */
#define NUM_LIZARDS          20

/*
 * Number of cat threads to create
 */
#define NUM_CATS             2

/*	
 * Maximum lizards crossing at once before alerting cats
 */
#define MAX_LIZARD_CROSSING  4

/*
 * Maximum seconds for a lizard to sleep
 */
#define MAX_LIZARD_SLEEP     3

/*
 * Maximum seconds for a cat to sleep
 */
#define MAX_CAT_SLEEP        3

/*
 * Maximum seconds for a lizard to eat
 */
#define MAX_LIZARD_EAT       5

/*
 * Number of seconds it takes to cross the driveway
 */
#define CROSS_SECONDS        2


/*
 * Declare global variables here
 */
mutex stateMutex; // CS BT mutex to protect shared state variables
mutex runningMutex; // CS BT mutex to protect running variable
int activeCrossings = 0; // CS BT counter for active crossings
int peakCrossings = 0; // CS BT counter for peak crossings
sem_t cross_sem; // CS BT: semaphore to limit the number of lizard crossing at a time
mutex crossing_sago_to_monkey; // CS BT lock for unidirectional crossing
mutex crossing_monkey_to_sago; // CS BT lock for unidirectional crossing
mutex access_2monkey_lock;     // CS BT lock for restricting access to sago2monkey counter
mutex access_2sago_lock;       // CS BT lock for restricting access to monkey2sago counter
/**************************************************/
/* Please leave these variables alone.  They are  */
/* used to check the proper functioning of your   */
/* program.  They should only be used in the code */
/* I have provided.                               */
/**************************************************/
int numCrossingSago2MonkeyGrass;
int numCrossingMonkeyGrass2Sago;
int debug;
int running;
/**************************************************/



/**
 * This class models a cat that sleep, wakes-up, checks on lizards in the driveway
 * and goes back to sleep. If the cat sees enough lizards it "plays" with them.
 */
class Cat {
	
	int       _id;        // the Id of the cat
	thread*   _catThread; // the thread simulating the cat
	
	public:
		Cat (int id);
      ~Cat() { delete _catThread; } // CS BT destructor to delete thread;
		int getId();
		void run();
		void wait();
    
    private:
		void sleepNow();

        static void catThread (Cat *aCat); 
};

/**
 * Constructs a cat.
 *
 * @param id - the Id of the cat 
 */
Cat::Cat (int id)
{
	_id = id;
  _catThread = NULL; // CS BT
}

/**
 * Returns the Id of the cat.
 *
 * @return the Id of a cat
 */
int Cat::getId()
{
	return _id;
}


/**
 * Launches a cat thread.
 * 
 * Status: complete - Make changes to this code.
 */
 void Cat::run() 
 {
	 // launch the thread to simulate the cat's behavior	 
	 _catThread = new thread ( catThread, this); // CS BT
 }
 
 /**
  * Waits for a cat to finish running.
  *
  * Status: complete - Make changes to this code.
  */
 void Cat::wait()
 {
	 // wait for the thread to terminate
   if (_catThread != NULL) // CS BT
	    _catThread->join(); // CS BT
 }
 
 
/**
 * Simulate a cat sleeping for a random amount of time
 *
 *
 * @return N/A
 *
 * Status: Complete - No need to change any of this code.
 */
void Cat::sleepNow()
{
	int sleepSeconds;

	sleepSeconds = 1 + (int)(random() / (double)RAND_MAX * MAX_CAT_SLEEP);

	if (debug)
    {
		cout << "[" << _id << "] cat sleeping for " << sleepSeconds << " seconds" << endl;
		cout << flush;
    }

	sleep( sleepSeconds );

	if (debug)
    {
		cout << "[" << _id << "] cat awake" << endl;
		cout << flush;
    }
}

/**
  *
  * This simulates a cat that is sleeping and occasionally checking on
  * the driveway on lizards.
  * 
  * @param aCat - a cat that is being run concurrently
  * 
  * @return - N/A
  *
  * Status: complete
  */
void Cat::catThread (Cat *aCat)
{
	
	if (debug)
    {
		cout << "[" << aCat->getId() << "] cat is alive\n";
		cout << flush;
    }

    unique_lock<mutex> runningGuard(runningMutex); // CS BT lock running variable

	while(running)
    {
      runningGuard.unlock(); // CS BT unlock running variable
		aCat->sleepNow();
      stateMutex.lock(); // CS BT lock state variables


    //block access to counter variables to check for too many lizards crossing
    //access_2monkey_lock.lock();  // CS BT lock access to sago2monkey counter
    //access_2sago_lock.lock();  // CS BT lock access to monkey2sago counter
		/*
	     * Check for too many lizards crossing
	     */
		if (numCrossingSago2MonkeyGrass + numCrossingMonkeyGrass2Sago > MAX_LIZARD_CROSSING)
		{
		  cout << "\tThe cats are happy - they have toys.\n";
		  exit( -1 );
		}
    //access_2sago_lock.unlock();  // CS BT unlock access to monkey2sago counter
    //access_2monkey_lock.unlock();  // CS BT unlock access to sago2monkey counter
    stateMutex.unlock(); // CS BT unlock state variables
    runningGuard.lock(); // CS BT lock running variable
    }
}

 

class Lizard {
	int     _id;      // the Id of the lizard
	thread* _aLizard; // the thread simulating the lizard

	public:
		Lizard(int id);
      ~Lizard() { delete _aLizard; } // CS BT destructor to delete thread;
		int getId();
        void run();
        void wait();

    private:
		void sago2MonkeyGrassIsSafe();
		void crossSago2MonkeyGrass();
		void madeIt2MonkeyGrass();
		void eat();
		void monkeyGrass2SagoIsSafe();
		void crossMonkeyGrass2Sago();
		void madeIt2Sago();
		void sleepNow();

        static void lizardThread(Lizard *aLizard);
	
};


/**
 * Constructs a lizard.
 *
 * @param id - the Id of the lizard 
 */
Lizard::Lizard (int id)
{
	_id = id;
  _aLizard = NULL; // CS BT
}

/**
 * Returns the Id of the lizard.
 *
 * @return the Id of a lizard
 * 
 * Status: Complete - No need to change any of this code
 */
int Lizard::getId()
{
	return _id;
}

/**
 * Launches a lizard thread.
 * 
 * Status: Complete - No need to change any of this code.
 */
 void Lizard::run() 
 {
	 // launch the thread to simulate the lizard's behavior
    _aLizard = new thread ( lizardThread, this); 
 }
 
 /**
  * Waits for a lizard to finish running.
  *
  * Status: Complete - No need to change any of this code.
  */
 void Lizard::wait()
 {
	 // wait for the thread to terminate
	if (_aLizard != NULL) {
        _aLizard->join();
    } 
 }
 

/**
 * Simulate a lizard sleeping for a random amount of time
 *
 * Status: Complete - No need to change any of this code.
 */
void Lizard::sleepNow()
{
	int sleepSeconds;

	sleepSeconds = 1 + (int)(random() / (double)RAND_MAX * MAX_LIZARD_SLEEP);

	if (debug)
    {
      cout << "[" << _id << "] sleeping for " << sleepSeconds << " seconds" << endl;
      cout << flush;
    }

	sleep( sleepSeconds );

	if (debug)
    {
      cout << "[" << _id << "] awake" << endl;
      cout << flush;
    }
}



 
/**
 *
 * Returns when it is safe for this lizard to cross from the sago
 * to the monkey grass.   Should use some synchronization 
 * facilities (lock/semaphore) here.
 *
 * Status: complete
 */
void Lizard::sago2MonkeyGrassIsSafe()
{
	if (debug)
    {
		cout << "[" << _id << "] checking  sago -> monkey grass" << endl;
		cout << flush;
    }

    //check unidirectional and wait if lizard are crossing monkey2sago
    if(UNIDIRECTIONAL)
      crossing_sago_to_monkey.lock(); // CS BT 

    //check if it is safe to cross
    sem_wait(&cross_sem); // CS BT wait for a permit to cross
	


	if (debug)
    {
		cout << "[" << _id << "] thinks  sago -> monkey grass  is safe" << endl;
		cout << flush;
    }
}


/**
 *
 * Delays for 1 second to simulate crossing from the sago to
 * the monkey grass. 
 *
 * Status: complete
 */
void Lizard::crossSago2MonkeyGrass()
{
  stateMutex.lock(); // CS BT lock state variables

	if (debug)
    {
      cout << "[" << _id << "] crossing  sago -> monkey grass" << endl;
      cout << flush;
    }

    //if unidirectional and this is the first crossing
      if (numCrossingSago2MonkeyGrass == 0 && UNIDIRECTIONAL)
    { // CS BT check unidirectional
          crossing_monkey_to_sago.unlock(); // CS BT unlock other direction
    } // CS BT
    
    stateMutex.unlock(); // CS BT unlock state variables
  //lock access to shared counter data
  access_2monkey_lock.lock(); // CS BT lock access to sago2monkey counter

	/*
	 * One more crossing this way
	 */
	numCrossingSago2MonkeyGrass++;

  //release access to shared counter data
  access_2monkey_lock.unlock(); // CS BT unlock access to sago2monkey counter

	/*
     * Check for lizards cross both ways
     */
	if (numCrossingMonkeyGrass2Sago && UNIDIRECTIONAL)
    {
		cout << "\tCrash!  We have a pile-up on the concrete." << endl;
		cout << "\t" << numCrossingSago2MonkeyGrass << " crossing sago -> monkey grass" << endl;
		cout << "\t" << numCrossingMonkeyGrass2Sago << " crossing monkey grass -> sago" << endl;
		exit( -1 );
    }


	/*
     * It takes a while to cross, so simulate it
     */
    ++activeCrossings;
    if(activeCrossings > peakCrossings) peakCrossings = activeCrossings; // CS BT update peak crossings
    if(debug) cout << "Crossing total: " << activeCrossings << endl; // CS BT 
    stateMutex.unlock(); // CS BT unlock state variables
    
	sleep( CROSS_SECONDS );
    stateMutex.lock(); // CS BT lock state variables
    --activeCrossings; // CS BT decrement active crossings

  //lock access to shared counter data
  access_2monkey_lock.lock(); // CS BT lock access to sago2monkey counter
    /*
     * That one seems to have made it
     */
    numCrossingSago2MonkeyGrass--;

  //release access to shared counter data
  access_2monkey_lock.unlock(); // CS BT unlock access to sago2monkey counter


    //if unidirectional and lizards are not still crossing, allow other side to cross
        if(numCrossingSago2MonkeyGrass == 0 && UNIDIRECTIONAL) //check unidirectional and no lizards crossing this way
    { // CS BT 
        crossing_monkey_to_sago.unlock(); // CS BT unlock other direction
    } // CS BT
    stateMutex.unlock(); // CS BT unlock state variables
}


/**
 * Tells others they can go now
 *
 * Status: complete
 */
void Lizard::madeIt2MonkeyGrass()
{
  lock_guard<mutex> lock(stateMutex); // CS BT lock state variables
	/*
     * Whew, made it across
     */
	if (debug)
    {
		cout << "[" << _id << "] made the  sago -> monkey grass  crossing" << endl;
		cout << flush;
    }

    //signal that another lizard can cross
    sem_post(&cross_sem); // CS BT

    //unlock other side if no lizards crossing this way and unidirectional
    if(numCrossingSago2MonkeyGrass == 0 && UNIDIRECTIONAL)
      crossing_monkey_to_sago.unlock(); //CS BT unlock other direction



}


/**
 * Simulate a lizard eating for a random amount of time
 *
 * Status: Complete - No need to change any of this code.
 */
void Lizard::eat()
{
	int eatSeconds;

	eatSeconds = 1 + (int)(random() / (double)RAND_MAX * MAX_LIZARD_EAT);

	if (debug)
    {
		cout << "[" << _id << "] eating for " << eatSeconds << " seconds" << endl;
		cout << flush;
    }

	/*
     * Simulate eating by blocking for a few seconds
     */
	sleep( eatSeconds );

	if (debug)
    {
      cout << "[" << _id << "] finished eating" << endl;
      cout << flush;
    }
}


/**
 * Returns when it is safe for this lizard to cross from the monkey
 * grass to the sago.   Should use some synchronization 
 * facilities (lock/semaphore) here.
 *
 * Status: Complete - No need to change any of this code.
 */
void Lizard::monkeyGrass2SagoIsSafe()
{
	if (debug)
    {
		cout << "[" << _id << "] checking  monkey grass -> sago" << endl;
		cout << flush;
    }

    if(UNIDIRECTIONAL)
      crossing_monkey_to_sago.lock(); // CS BT lock other direction

    //check to see if it is safe to cross from monkey grass to sago
    sem_wait(&cross_sem); // CS BT wait for it to be safe to cross


	if (debug)
    {
		cout << "[" << _id << "] thinks  monkey grass -> sago  is safe" << endl;
		cout << flush;
    }
}



/**
 * Delays for 1 second to simulate crossing from the monkey
 * grass to the sago. 
 *
 * Status: complete
 */
void Lizard::crossMonkeyGrass2Sago()
{
    stateMutex.lock(); // CS BT lock state variables 
  
	if (debug)
    {
		cout << "[" << _id << "] crossing  monkey grass -> sago" << endl;
		cout << flush;
    }

    //check unidirectional and first crossing
    if(UNIDIRECTIONAL && numCrossingMonkeyGrass2Sago == 0)
      crossing_sago_to_monkey.lock(); // CS BT lock other direction

    //block access to shared counter data
    access_2sago_lock.lock(); // CS BT lock access to monkey2sago counter

    /*
     * One more crossing this way
     */
	numCrossingMonkeyGrass2Sago++;

    access_2sago_lock.unlock(); // CS BT unlock access to monkey2sago counter

  
    /*
     * Check for lizards cross both ways
     */
	if (numCrossingSago2MonkeyGrass && UNIDIRECTIONAL)
    {
		cout << "\tOh No!, the lizards have cats all over them." << endl;
		cout << "\t " << numCrossingSago2MonkeyGrass << " crossing sago -> monkey grass" << endl;
		cout << "\t " << numCrossingMonkeyGrass2Sago << " crossing monkey grass -> sago" << endl;
		exit( -1 );
    }

	/*
     * It takes a while to cross, so simulate it
     */
    ++activeCrossings;
    if(activeCrossings > peakCrossings) peakCrossings = activeCrossings; // CS BT update peak crossings
    if(debug) cout << "Crossing total: " << activeCrossings << endl; // CS BT 
    stateMutex.unlock(); // CS BT unlock state variables
	sleep( CROSS_SECONDS );
    stateMutex.lock(); // CS BT lock state variables
    --activeCrossings; // CS BT decrement active crossings


  //block access to shared counter data
  access_2sago_lock.lock(); // CS BT lock access to monkey2sago counter

	/*
     * That one seems to have made it
     */
	numCrossingMonkeyGrass2Sago--;

  access_2sago_lock.unlock(); // CS BT unlock access to monkey2sago counter
    stateMutex.unlock(); // CS BT unlock state variables
}


/**
 *
 * Tells others they can go now
 *
 * Status: complete
 */
void Lizard::madeIt2Sago()
{
  lock_guard<mutex> guard(stateMutex); // CS BT lock state variables
	/*
     * Whew, made it across
     */
	if (debug)
    {
		cout << "[" << _id << "] made the  monkey grass -> sago  crossing" << endl;
		cout << flush;
    }

    //signal that it is safe to cross
    sem_post(&cross_sem); // CS BT signal crossing semaphore

    //unlock other side if no lizards crossing this way and unidirectional
    if(numCrossingMonkeyGrass2Sago == 0 && UNIDIRECTIONAL)
      crossing_sago_to_monkey.unlock(); // CS BT unlock other direction
}

/**
  * Follows the algorithm provided in the assignment
  * description to simulate lizards crossing back and forth
  * between a sago palm and some monkey grass. 
  *  
  * @param aLizard - the lizard to be executed concurrently
  *
  * @return N/A
  
  * Status: complete
  */
void Lizard::lizardThread(Lizard *aLizard)
{	
	if (debug)
    {
      cout << "[" << aLizard->getId() << "] lizard is alive" << endl;
      cout << flush;
    }

    unique_lock<mutex> runningGuard(runningMutex); // CS BT lock running variable
	while(running)
    {
      runningGuard.unlock(); // CS BT unlock running variable
      /* 
       * Follow the algorithm given in the assignment
       * using calls to the functions declared above.
       * You'll need to complete the implementation of
       * some functions by filling in the code.  Some  
       * are already completed - see the comments.
       */

      //sleep for up to MAX_LIZARD_SLEEP seconds
      aLizard->sleepNow();

      //wait until it is safe to cross from the sago to the monkey grass
      aLizard->sago2MonkeyGrassIsSafe(); // CS BT
      //cross from the sago to the monkey grass in CROSS_SECONDS seconds
      aLizard->crossSago2MonkeyGrass(); // CS BT
      //announce that it has made it across from the sago to the monkey grass
      aLizard->madeIt2MonkeyGrass(); // CS BT
      //eat in the monkey grass for up to MAX_LIZARD_EAT seconds
      aLizard->eat(); // CS BT
      //wait until it is safe to cross from the monkey grass to the sago
      aLizard->monkeyGrass2SagoIsSafe(); // CS BT
      //cross from the monkey grass to the sago in CROSS_SECONDS seconds
      aLizard->crossMonkeyGrass2Sago();  // CS BT
      //announce that it has made it across from the monkey grass to the sago
      aLizard->madeIt2Sago(); // CS BT
      runningGuard.lock(); // CS BT lock running variable
    }

}
 

/*
 * main()
 *
 * Should initialize variables, locks, semaphores, etc.
 * Should start the cat thread and the lizard threads
 * Should block until all threads have terminated
 * Status: complete
 */
int main(int argc, char **argv)
{
	/*
	 * Declare local variables
     */




	/*
     * Check for the debugging flag (-d)
     */
	debug = 0;
	if (argc > 1)
		if (strncmp(argv[1], "-d", 2) == 0)
			debug = 1;


	/*
     * Initialize variables
     */
	numCrossingSago2MonkeyGrass = 0;
	numCrossingMonkeyGrass2Sago = 0;
	running = 1;


	/*
     * Initialize random number generator
	 */
	srandom( (unsigned int)time(NULL) );


	/*
     * Initialize locks and/or semaphores
     */
  
     sem_init(&cross_sem, 0, MAX_LIZARD_CROSSING); // CS BT initialize crossing semaphore



	/*
     * Create NUM_LIZARDS lizard threads
     */
    vector<Lizard*> allLizards;
    for (int i=0; i < NUM_LIZARDS; i++) {
	    allLizards.push_back(new Lizard(i));
    }    
    

    /*
     * Create NUM_CATS cat threads
     */
	 
    vector<Cat*> allCats;               // CS BT
    for (int i=0; i < NUM_CATS; i++) {  // CS BT
      allCats.push_back(new Cat(i));    // CS BT
    }                                   // CS BT

	/*
	 * Run NUM_LIZARDS and NUM_CATS threads
	 */
    for (int i=0; i < NUM_LIZARDS; i++) {
        allLizards[i]->run();
    }

    for (int i=0; i < NUM_CATS; i++) {  // CS BT
      allCats[i]->run();                // CS BT
    }                                   // CS BT

	/*
     * Now let the world run for a while
     */
	sleep( WORLDEND );


	/*
     * That's it - the end of the world
     */
    runningMutex.lock(); // CS BT lock running variable
	running = 0;
    runningMutex.unlock(); // CS BT unlock running variable


    /*
     * Wait until all threads terminate
     */

    for(int i = 0; i < NUM_LIZARDS; i++) {  // CS BT wait for all lizard threads to terminate
        allLizards[i]->wait();              // CS BT
    }
    for(int i = 0; i < NUM_CATS; i++) {  // CS BT wait for all cat threads to terminate
        allCats[i]->wait();              // CS BT
    }




	/*
     * Delete the locks and semaphores
     */
    sem_destroy(&cross_sem); // CS BT destroy crossing semaphore
	 
	 
	 
	/*
	 * Delete all cat and lizard objects
	 */
  for(Lizard* lizard : allLizards) delete lizard; // CS BT delete lizard objects
	for(Cat* cat : allCats) delete cat; // CS BT delete cat objects



	/*
     * Exit happily
     */
  cout << "max lizard crossings: " << peakCrossings << endl; // CS BT print peak crossings
  cout << "Lizards still crossing (fail): " << activeCrossings << endl; // CS BT print final crossings
	return 0;
}






