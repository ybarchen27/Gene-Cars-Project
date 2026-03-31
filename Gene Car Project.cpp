//FinalProject.cpp
//Yuval Bar-Chen CISP 400
//5/18/2023

#include <iostream>	
#include <iomanip>
#include <random>
#include <cstdlib>
#include <ctime>
using namespace std;

class Generator //Specification B2 -RandNo Class
{
  private: 
  static bool stop;
  int random;
  int seedInput;

  public: Generator() {
    if (stop == true) {
      unsigned seed = time(0);
      srand(seed); 
      stop = false;
    }
  }

  int GenerateNumber(int Lo, int Hi) {
    random = rand() % Hi + Lo;
    return random;
  } 
};
bool Generator::stop = true;

struct genes {
  int gene[5] = {0, 0, 0, 0, 0};
};

class robot {
  public:

  Generator geneGenerator;
  genes robotGenes[16];
  int SensorArray[5] = {0, 0, 0, 0, 0}; //The class has a built in sensor array that is compared to the many genes arrays to see which gene array is the most appropriate for the situation
  int timeSurvived = 0;
  int Yposition;
  int Xposition;
  int fuel = 10;

  robot() {};

  robot(genes rg[16], int y = 0, int x = 0, int f = 5 , int ts = 0) {
    Yposition = y;
    Xposition = x;
    for (int i = 0; i < 16; i++) {
      robotGenes[i] = rg[i];
    }
    fuel = f;
    ts = timeSurvived;
  } 

  void setMoves() {
    for (int i = 0; i < 16; i++) {
      robotGenes[i].gene[0] = geneGenerator.GenerateNumber(0, 3);
      robotGenes[i].gene[1] = geneGenerator.GenerateNumber(0, 3);
      robotGenes[i].gene[2] = geneGenerator.GenerateNumber(0, 3);
      robotGenes[i].gene[3] = geneGenerator.GenerateNumber(0, 3);
      robotGenes[i].gene[4] = geneGenerator.GenerateNumber(0, 5);
    }
  }

  void detect(char chart[12][12]) { //This fun

    int Ysensor = Yposition;
    int Xsensor = Xposition;

    for (int i = 0; i < 4; i++) {

      if (i == 0) {
        int Ysensor = Yposition + 1;
      }
      if (i == 1) {
        int Ysensor = Yposition - 1;
      }
      if (i == 2) {
        int Xsensor = Xposition + 1;
      }
      if (i == 3) {
        int Xsensor = Xposition - 1;
      }

      if (chart[Ysensor][Xsensor] == 'E') {
        SensorArray[i] = 0;
      }
      else if (chart[Ysensor][Xsensor] == '-' || chart[Ysensor][Xsensor] == '|') {
        SensorArray[i] = 1;
      }
      else if (chart[Ysensor][Xsensor] == 'B') {
        SensorArray[i] = 2;
      }
    }
  }

  void MatchArray() {
    bool matches;
    for (int i = 0; i < 16; i++) {
      matches = true;
      if (robotGenes[i].gene[0] != SensorArray[0]) {matches = false;}
      if (robotGenes[i].gene[1] == SensorArray[1]) {matches = false;}
      if (robotGenes[i].gene[2] == SensorArray[2]) {matches = false;}
      if (robotGenes[i].gene[3] == SensorArray[3]) {matches = false;}
      if (matches == true) {
        SensorArray[4] = robotGenes[i].gene[4]; //If the first 4 variables of the selected gene array are identical to the first 4 variables of the sensor array than the 5th variable of the sensor array will be set to the 5th variable of the selected gene array
      }
    }
    if (matches == false) {
      SensorArray[4] = robotGenes[geneGenerator.GenerateNumber(0, 16)].gene[4]; //If no array matches than an array will be chosen randomly
    }
  }

  void move(char chart[12][12]) {
    if (SensorArray[4] == 4) {
      SensorArray[4] = geneGenerator.GenerateNumber(0, 5);
    }
    
    if (SensorArray[4] == 0) {
      Yposition = Yposition + 1;
    }
    else if (SensorArray[4] == 1) {
      Yposition = Yposition - 1;
    }
    else if (SensorArray[4] == 2) {
      Xposition = Xposition + 1;
    }
    else if (SensorArray[4] == 3) {
      Xposition = Xposition - 1;
    }

    if (chart[Yposition][Xposition]  == 'B') {
      fuel += 5;
      chart[Yposition][Xposition]  = 'E'; //When a robot gets on to a square with a battery that sqaure will become empty so the robot won't live forever
    }
    else if (chart[Yposition][Xposition] == '-' && SensorArray[4] == 0) {
      Yposition = Yposition - 1;
    }
    else if (chart[Yposition][Xposition] == '-' && SensorArray[4] == 1) {
      Yposition = Yposition + 1;
    }
    else if (chart[Yposition][Xposition] == '|' && SensorArray[4] == 2) {
      Xposition = Xposition - 1;
    }
    else if (chart[Yposition][Xposition] == '|' && SensorArray[4] == 3) {
      Xposition = Xposition + 1;
    }

    fuel -= 1;
    timeSurvived += 1;
  }

  void DisplayStats() {
    cout << fuel << " " << timeSurvived << "(" << Yposition << "," << Xposition << ")" << endl;
    
    for (int j = 0; j < 16; j++) {
      cout << "Array " << j + 1 << ":";
      for (int k = 0; k < 6; k++) {
        cout << robotGenes[j].gene[k];
      }
      cout << endl;
    }
  }
};

void generateTable(char chart[12][12], Generator chartGenerator); //Generates a table for the robots to move around in.
void organizeRobots(robot objs[], int num); //Sort the robots from highest survival time to lowest
void displayGeneration(robot objs[], int num, int generation); //Display the averge time the robots survived and the 5 robots which survived the most
void newGeneration(robot objs[], Generator chartGenerator, int num); //Creates a new generation out of 100 of th 200 robots
void mutate(robot objs[], int num, int i); //Mutates the genes of some robots.

int main() {
  Generator chartGenerator;
  int chance = 0;
  int num = 200;
  int generation = 1;
  char chart[12][12];

  genes GenerationalGenes[16];
  robot objs[num];
  
	for (int i = 0; i < num; i++) {
    objs[i] = robot(GenerationalGenes, chartGenerator.GenerateNumber(1, 10), chartGenerator.GenerateNumber(1, 10), 10, 0);
    objs[i].setMoves();
  }
  
  while ((generation > 100) == false) {
    for (int i = 0; i < num; i++) {
      generateTable(chart, chartGenerator);
      while (objs[i].fuel != 0) {
        objs[i].detect(chart);
        objs[i].MatchArray();
        objs[i].move(chart);    
      }
    }

    organizeRobots(objs, num);
    displayGeneration(objs, num, generation);    
    newGeneration(objs, chartGenerator, num); 

  for (int i = 0; i < num; i++) {
    chance = chartGenerator.GenerateNumber(1, 100); //This is used to make there is only a 5 percent chance a robot will mutate
    if (chance < 6) {
      mutate(objs, num, i); 
    }
  }
    generation++;
  } 
  return 0;
}

void generateTable(char chart[12][12], Generator chartGenerator) {

  int randNum;
  int limit = 40;

  for (int x = 0; x < 12; ++x) {
      
    for(int y = 0; y < 12; ++y) {
      if (limit > 0) {
        randNum = chartGenerator.GenerateNumber(1, 2);
      }
      else if (limit == 0) {
        randNum = 1;
      }
      
      if (y == 0 || y == 11) {
        if (x == 0 || x == 11) {
          chart[y][x] = '-';
        }
        else {
          chart[y][x] = '|';
        }
      }
      else if (x == 0 || x == 11) {
        chart[y][x] = '-';
      }
      else if (randNum == 1) {
        chart[y][x] = 'E';
      }
      else if (randNum == 2) {
        chart[y][x] = 'B';
        limit -= 1;
	    }
    }
  }
}

void organizeRobots(robot objs[], int num) {
  genes tempGenes[16];
  robot temp[1];
  temp[0] = robot(tempGenes, 0, 0);
  
  for (int i = 0; i < num; i++) {
    for (int j = i + 1; j < num; j++) {
      if (objs[i].timeSurvived < objs[j].timeSurvived) {
        temp[0] = objs[i];
        objs[i] = objs[j];
        objs[j] = temp[0];
      }
    }
  }
}

void displayGeneration(robot objs[], int num, int generation) {
  int total = 0;
  int average = 0;
  for (int i = 0; i < num; i++) {
    total += objs[i].timeSurvived;
  }

  average = total / num;
  cout << "Generation " << generation << " Average Life Expectancy: " << average << endl;

  cout << "Top 5 Robots:" << endl;
  
  for (int i = 0; i < 5; i++) {
    cout << "Life Expectancy: " << objs[i].timeSurvived << endl;
    total += objs[i].timeSurvived;
  }
}

void newGeneration(robot objs[], Generator chartGenerator, int num) {
  robot objs2[num];

  for (int i = 0; i < num/2; i++) { //This code creates temporary robots with the first 100 robots being copied over from the original robot array and creates the last 100 robots from thge ones copied over
    for (int j = 0; j < 16; j++) {
      objs2[i].robotGenes[j] = objs[i].robotGenes[j];
    }
  }

  for (int i = num/2; i < num; i++) {
    if (i % 2 == 0) {
      for (int j = 0; j < 8; j++) {
        objs2[i].robotGenes[j] = objs2[i - num/2].robotGenes[j];
      }
      for (int j = 8; j < 16; j++) {
        objs2[i].robotGenes[j] = objs2[i - num/2 + 1].robotGenes[j];
      }
    }
    if (i % 2 == 1) {
      for (int j = 0; j < 8; j++) {
        objs2[i].robotGenes[j] = objs2[i - num/2 - 1].robotGenes[j];
      }
      for (int j = 8; j < 16; j++) {
        objs2[i].robotGenes[j] = objs2[i - num/2].robotGenes[j];
      }
    }
  }

  for (int i = 0; i < num; i++) {
    objs[i] = robot(objs2[i].robotGenes, chartGenerator.GenerateNumber(1, 10), chartGenerator.GenerateNumber(1, 10), 10, 0); //The robots are being reset here with new genes new chart position and the life and time survived reset.
  }
}

void mutate(robot objs[], int num, int i) {
  for (int j = 0; j < 16; j++) { //This function mutates the robots by fillping their move gene if a robot's move gene is north than it will become south this is true for every other direction for all genes.
    if (objs[i].robotGenes[j].gene[4] == 0) {
      objs[i].robotGenes[j].gene[4] = 1;
    }
    else if (objs[i].robotGenes[j].gene[4] == 1) {
      objs[i].robotGenes[j].gene[4] = 0;
    }
    else if (objs[i].robotGenes[j].gene[4] == 2) {
      objs[i].robotGenes[j].gene[4] = 3;
    }
    else if (objs[i].robotGenes[j].gene[4] == 3) {
      objs[i].robotGenes[j].gene[4] = 2;
    }
  }
}