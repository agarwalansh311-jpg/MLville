#include <iostream>
#include <cstring>
#include <cstdlib>
#include <ctime>
using namespace std;
long long constrain(long long val, long long min, long long max) {
    if (val<min) return min;
    if (val>max) return max;
    return val;
}
unsigned short treasury=2000; //money with government
unsigned int money_supply=10000; //money yet to be in hands of the people or the government
unsigned short food_supply=1000; //amount of food in the market
unsigned short wants_supply=500; //amount of wants in the market
unsigned short wants_wage=(wants_supply!=0 ? constrain(money_supply*5/(wants_supply*2),1,money_supply/50) : money_supply/150); //how much one is paid for producing wants
unsigned short food_wage=(food_supply!=0 ? constrain(money_supply*5/(food_supply*2),1,money_supply/50) : money_supply/150); //how much one is paid for producing food
unsigned short wants_price=(wants_supply!=0 ? 100000/wants_supply : ~0); //cost of 25 food
unsigned short food_price=(food_supply!=0 ? 50000/food_supply : ~0); //cost of 5 wants
unsigned char tax=20; //amount paid to government per purchase
unsigned char repression=0; //repression towards to people
unsigned short avg_anger;
unsigned short avg_fear;
unsigned short avg_happiness;
unsigned short avg_food;
unsigned short avg_age; // average values of the city
unsigned char prez=0; //index value of the president
unsigned int prez_deaths=0; //number of deaths of the president in the last 1000 ticks
class person {
  public:
  unsigned short money; //money that the person has
  unsigned char food=255; //food that the person has
  unsigned char anger=0;
  unsigned char fear=0;
  unsigned char happiness=255; //feeling of the person
  unsigned char age=18; //age of person
  unsigned char g_relations=0; //variable for both running for office and rebelling
  signed char weight[82]={}; //weights for the person's neural network
  person() { //use at start for rand population
    money=rand()%256;
    for (int i=0;i<sizeof(weight);i++) {
      weight[i]=(rand()%256)-128;
    }
  }
  person(const person& p) { //use for reproduction/repopulation
    money=constrain(p.money+(rand()%21)-10,0,256*256-1);
    happiness=constrain(p.happiness+(rand()%21)-10,15,255);
    food=constrain(p.food+(rand()%21)-10,15,255);
    anger=constrain(p.anger+(rand()%21)-10,0,255);
    fear=constrain(p.fear+(rand()%21)-10,0,255);
    for (int i=0;i<sizeof(weight);i++) {
      weight[i]=constrain(p.weight[i]+(rand()%21)-10,-128,127);
    } //mutations of existing person
  }
  void decide() { //function for taking the inputs and outputting the person's decisions
    unsigned char input[8]={(unsigned char)money/256,food,anger,fear,happiness,age,(unsigned char)constrain(food_price+tax,0,255),repression}; //inputs for the person
    unsigned char hidden[6]={}; //hidden layer
    long out[4]={}; //output layer
    int w=0;
    for (int h=0;h<6;h++) { //loop for calculating hidden layer
      for (int i=0;i<8;i++) {
        hidden[h]+=input[i]*weight[w];
        w++;
      }
      hidden[h]+=weight[w]*128; //addition of biases
      w++;
    }
    for (int o=0;o<4;o++) { //loop for output layer
      for (int h=0;h<6;h++) {
        out[o]+=hidden[h]*weight[w];
        w++;
      }
      out[o]+=weight[w]*128; //output biases
      w++;
    }
    // conversion of output layer values to actual decisions
    if (out[0]>0 && money_supply>wants_wage) { //go to work for wants
      money=constrain(money+wants_wage,0,256*256-1);
      wants_supply=constrain(wants_supply+5,0,256*256-1);
      money_supply=constrain(money_supply-wants_wage,0,~0UL);
    }else if (out[0]<0 && money_supply>food_wage) { //go to work for food
      money=constrain(money+food_wage,0,256*256-1);
      food_supply=constrain(food_supply+11,0,256*256-1);
      money_supply=constrain(money_supply-food_wage,0,~0UL);
    }
    if (out[1]>0) { //run for office
      g_relations|=1;
    }
    if (out[2]>0 && money>50) { //rebel
      g_relations|=2;
      money-=50;
      money_supply=constrain(money_supply+50,0,~0UL);
    } else { //dont rebel
      g_relations&=~2;
    }
    if (out[3]>0 && money>wants_price+tax && wants_supply>5) { //buy wants
      wants_supply=constrain(wants_supply-5,0,256*256-1);
      money=constrain(money-(wants_price+tax),0,256*256-1);
      happiness=constrain(happiness+5,0,255);
      treasury=constrain(treasury+tax,0,256*256-1);
      money_supply=constrain(money_supply+wants_price,0,~0UL);
    }
  }
};
class government:public person { //president class using the same weights as the person
  public:
  government(person& p) { //create president by copying the person
    age=p.age;
    money=p.money;
    food=p.food;
    anger=p.anger;
    fear=p.fear;
    happiness=p.happiness;
    for (int i=0;i<sizeof(weight);i++) {
      weight[i]=p.weight[i];
    }
  }
  void govern() { //decision function for the president, math is the same output to decision mapping differs
    unsigned char input[8]={(unsigned char)treasury/256,avg_food,avg_anger,avg_fear,avg_happiness,avg_age,(unsigned char)constrain(tax+food_price,0,255),repression};
    unsigned char hidden[6]={};
    long out[4]={};
    int w=0;
    for (int h=0;h<6;h++) {
      for (int i=0;i<8;i++) {
        hidden[h]+=input[i]*weight[w];
        w++;
      }
      hidden[h]+=weight[w]*128;
      w++;
    }
    for (int o=0;o<4;o++) {
      for (int h=0;h<6;h++) {
        out[o]+=hidden[h]*weight[w];
        w++;
      }
      out[o]+=weight[w]*128;
      w++;
    }
    if (out[0]>1L<<17 || out[0]<-(1L<<17)) { //people want to go to work, increase taxes
      tax=constrain(tax+5*out[0]/abs(out[0]),10,40);
    }
    //out[1] is unused as a president that has been voted for will likely have the run for office command be true, may be used in the future
    if (out[2]>0) { //people want to rebel, increase repression
      repression=constrain(repression+10,0,255);
    } else if(repression>100) {
      repression=constrain(repression-20,0,255);
    }
    if (out[3]>0 && treasury>400) { //people want to buy wants, expand money supply
      treasury=constrain(treasury-400,0,256*256-1);
      money_supply=constrain(money_supply+400,0,~0UL);
    }
  }
};
person pop[100]; //city/small country of 100 people
int votes[100]={0}; //array for votes for candidates, meant for Elect()
unsigned long long tickcount=0; //simulated days counter

int Elect() {
  memset(votes,0,sizeof(votes)); //set votes to 0 for all
  char winner=0; //failsafe if noone runs
  for (int i=0; i<100; i++) { //citizen loop
    char best=0;
    int j;
    unsigned long long least_sum=~0ULL; //highest possible value
    for (j=0; j<100; j++) { //candidate loop
      if (!(pop[j].g_relations&1)) continue; //ignore non-candidates
      unsigned long sum=0;
      for (int w=0; w<82; w++) {
        sum+=abs((int)pop[j].weight[w]-(int)pop[i].weight[w]); //comparison of brains to choose votes
      }
      if (sum<least_sum) {
        least_sum=sum;
        best=j;
      }
    }
    votes[best]++; //vote for closest weights
  }
  for (int i=0; i<100; i++) { //check for most votes
    pop[i].g_relations&=~1;
    if (votes[i]>votes[winner]) {
      winner=i;
    }
  }
  return winner; //send back index of winner of the election
}

void tick() {
  wants_wage=(wants_supply!=0 ? constrain(money_supply*5/(wants_supply*2),1,money_supply/50) : money_supply/150);
  food_wage=(food_supply!=0 ? constrain(money_supply*5/(food_supply*2),1,money_supply/50) : money_supply/150);
  wants_price=(wants_supply!=0 ? 100000/wants_supply : ~0);
  food_price=(food_supply!=0 ? 50000/food_supply : ~0);
  avg_anger=0;
  avg_fear=0;
  avg_happiness=0;
  avg_food=0;
  avg_age=0; //reset values
  int rnd=rand()%365; //chooses aging, set to be rand as some years are more eventful than others
  unsigned char rebellion=0; //counter of rebels this tick
  if (treasury>repression*20) { //repression costs
    money_supply+=repression*20;
    treasury-=repression*20;
  } else { //failure to keep enough money in treasury
    pop[prez].age=101; //kill command
    prez=Elect(); //find replacement
    tax=20;
    repression=0; //reset values
    prez_deaths++; //increment counter
  }
  for (int i=0;i<100;i++) { //loops through the people
    avg_anger+=pop[i].anger;
    avg_fear+=pop[i].fear;
    avg_happiness+=pop[i].happiness;
    avg_food+=pop[i].food;
    avg_age+=pop[i].age; //adds their values for finding the mean
    if (pop[i].food<=5 && pop[i].money>food_price+tax && food_supply>25) { //buy food
      pop[i].money-=food_price+tax;
      pop[i].food=constrain(pop[i].food+25,0,255);
      food_supply-=25;
      treasury+=tax;
      money_supply=constrain(money_supply+food_price,0,~0UL);
    }
    if (pop[i].age>=100 || pop[i].food<=0 || pop[i].happiness<=0) { //old age/starved/suicide
      pop[i]=person(pop[rand()%100]); //overwrite dead person
    }
    pop[i].decide(); //run decision function
    rebellion+=(pop[i].g_relations&2)/2; //increment if they are a rebel
    if (rnd==0) { //year has passed
      pop[i].age++;
    }
    if (repression>150) { //make people scared, angry, and sad when repressed
      pop[i].fear=constrain(pop[i].fear+5,0,255);
      pop[i].anger=constrain(pop[i].anger+5,0,255);
      pop[i].happiness=constrain(pop[i].happiness-5,0,255);
    }
    if (tax>25) { //make people angry and sad when taxed a lot
      pop[i].anger=constrain(pop[i].anger+5,0,255);
      pop[i].happiness=constrain(pop[i].happiness-5,0,255);
    }
    if (pop[i].happiness>150) { //make people calm when happy
      pop[i].anger=constrain(pop[i].anger-10,0,255);
      pop[i].fear=constrain(pop[i].fear-10,0,255);
    }
    pop[i].food=constrain(pop[i].food-5,0,255); //eat food
  }
  avg_anger/=100;
  avg_fear/=100;
  avg_happiness/=100;
  avg_food/=100;
  avg_age/=100; //divide by population to find mean
  if (rebellion>50) { //rebellion overthrew president, same output as lack of treasury
    pop[prez].age=101;
    prez=Elect();
    repression=0;
    tax=20;
    prez_deaths++;
  }
  if (tickcount%2000==0) { //peaceful passover of presidency, president lives
    prez=Elect();
  }
  government president=government(pop[prez]); //make president object using the person who is president
  president.govern(); //make government decisions
  if (tickcount%10000==0 && tickcount<=2000000) { //you can remove the max tickcount check if you want to keep it training forever
  cout << "tick: "; cout << tickcount << endl;
  cout << "treasury: "; cout << treasury << endl;
  cout << "tax: "; cout << (int)tax << endl;
  cout << "repression: "; cout << (int)repression << endl;
  cout << "avg_anger: "; cout << avg_anger << endl;
  cout << "avg_fear: "; cout << avg_fear << endl;
  cout << "avg_happiness: "; cout << avg_happiness << endl;
  cout << "avg_food: "; cout << avg_food << endl;
  cout << "avg_age: "; cout << avg_age << endl;
  cout << "president: "; cout << (int)prez << endl;
  cout << "money supply: "; cout << money_supply << endl;
  cout << "food supply: "; cout << food_supply << endl;
  cout << "wants supply: "; cout << wants_supply << endl;
  cout << "president deaths: "; cout << prez_deaths << endl; //print status every 1000 ticks
  cout << endl;
  prez_deaths=0; //reset deaths
  }
  tickcount++; //increment number of ticks
}

void setup() {
  srand(time(nullptr));
  for (int i=0;i<100;i++) { //create starting population
    pop[i]=person();
  }
}

void loop() {
  tick(); //run a simulated day
}
int main() {
    setup();
    while(1) {
        loop();
    }
}