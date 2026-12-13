#include <Arduino.h>
unsigned short treasury=2000;
unsigned long money_supply=10000;
unsigned short food_supply=1000;
unsigned short wants_supply=500;
unsigned short wants_wage=(wants_supply!=0 ? constrain(money_supply*5/(wants_supply*2),1,money_supply/50) : money_supply/150);
unsigned short food_wage=(food_supply!=0 ? constrain(money_supply*5/(food_supply*2),1,money_supply/50) : money_supply/150);
unsigned short wants_price=(wants_supply!=0 ? 100000/wants_supply : ~0);
unsigned short food_price=(food_supply!=0 ? 50000/food_supply : ~0);
unsigned char tax=20;
unsigned char repression=0;
unsigned short avg_anger;
unsigned short avg_fear;
unsigned short avg_happiness;
unsigned short avg_food;
unsigned short avg_age;
unsigned char prez=0;
unsigned int prez_deaths=0;
class person {
  public:
  unsigned short money;
  unsigned char food=255;
  unsigned char anger=0;
  unsigned char fear=0;
  unsigned char happiness=255;
  unsigned char age=18;
  unsigned char g_relations=0;
  signed char weight[82]={};
  person() { //use at start for random population
    money=random()%256;
    for (int i=0;i<sizeof(weight);i++) {
      weight[i]=(random()%256)-128;
    }
  }
  person(const person& p) {
    money=constrain(p.money+(random()%21)-10,0,256*256-1);
    happiness=constrain(p.happiness+(random()%21)-10,15,255);
    food=constrain(p.food+(random()%21)-10,15,255);
    anger=constrain(p.anger+(random()%21)-10,0,255);
    fear=constrain(p.fear+(random()%21)-10,0,255);
    for (int i=0;i<sizeof(weight);i++) {
      weight[i]=constrain(p.weight[i]+(random()%21)-10,-128,127);
    }
  }
  void decide() {
    unsigned char input[8]={(unsigned char)money/256,food,anger,fear,happiness,age,(unsigned char)constrain(food_price+tax,0,255),repression};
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
    if (out[0]>0 && money_supply>wants_wage) { //go to work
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
    } else {
      g_relations&=~2;
    }
    if (out[3]>0 && money>wants_price+tax && wants_supply>5) {
      wants_supply=constrain(wants_supply-5,0,256*256-1);
      money=constrain(money-(wants_price+tax),0,256*256-1);
      happiness=constrain(happiness+5,0,255);
      treasury=constrain(treasury+tax,0,256*256-1);
      money_supply=constrain(money_supply+wants_price,0,~0UL);
    }
  }
};
class government:public person {
  public:
  government(person& p) {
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
  void govern() {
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
    if (out[0]>1L<<17 || out[0]<-(1L<<17)) { //people want to go to work/low treasury
      tax=constrain(tax+5*out[0]/abs(out[0]),10,40);
    }
    if (out[2]>0) { //people want to rebel
      repression=constrain(repression+10,0,255);
    } else if(repression>100) {
      repression=constrain(repression-20,0,255);
    }
    if (out[3]>0 && treasury>400) { //expansionary monetary policy
      treasury=constrain(treasury-400,0,256*256-1);
      money_supply=constrain(money_supply+400,0,~0UL);
    }
  }
};
person pop[100];
int votes[100]={0};
unsigned long long tickcount=0;
int Elect() {
  memset(votes,0,sizeof(votes));
  char winner=0;
  for (int i=0; i<100; i++) {
    char best=0;
    int j;
    unsigned long long least_sum=~0ULL;
    for (j=0; j<100; j++) {
      if (!(pop[j].g_relations&1)) continue;
      unsigned long sum=0;
      for (int w=0; w<82; w++) {
        sum+=abs((int)pop[j].weight[w]-(int)pop[i].weight[w]);
      }
      if (sum<least_sum) {
        least_sum=sum;
        best=j;
      }
    }
    votes[best]++;
  }
  for (int i=0; i<100; i++) {
    pop[i].g_relations&=~1;
    if (votes[i]>votes[winner]) {
      winner=i;
    }
  }
  return winner;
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
  avg_age=0;
  int rnd=random()%365;
  unsigned char rebellion=0;
  if (treasury>repression*20) {
    money_supply+=repression*20;
    treasury-=repression*20;
  } else {
    pop[prez].age=101;
    prez=Elect();
    tax=20;
    repression=0;
    prez_deaths++;
  }
  for (int i=0;i<100;i++) {
    avg_anger+=pop[i].anger;
    avg_fear+=pop[i].fear;
    avg_happiness+=pop[i].happiness;
    avg_food+=pop[i].food;
    avg_age+=pop[i].age;
    if (pop[i].food<=5 && pop[i].money>food_price+tax && food_supply>25) {
      pop[i].money-=food_price+tax;
      pop[i].food=constrain(pop[i].food+25,0,255);
      food_supply-=25;
      treasury+=tax;
      money_supply=constrain(money_supply+food_price,0,~0UL);
    }
    if (pop[i].age>=100 || pop[i].food<=0 || pop[i].happiness<=0) {
      pop[i]=person(pop[random()%100]);
    }
    pop[i].decide();
    rebellion+=(pop[i].g_relations&2)/2;
    if (rnd==0) {
      pop[i].age++;
    }
    if (repression>150) {
      pop[i].fear=constrain(pop[i].fear+5,0,255);
      pop[i].anger=constrain(pop[i].anger+5,0,255);
      pop[i].happiness=constrain(pop[i].happiness-5,0,255);
    }
    if (tax>25) {
      pop[i].anger=constrain(pop[i].anger+5,0,255);
      pop[i].happiness=constrain(pop[i].happiness-5,0,255);
    }
    if (pop[i].happiness>150) {
      pop[i].anger=constrain(pop[i].anger-10,0,255);
      pop[i].fear=constrain(pop[i].fear-10,0,255);
    }
    pop[i].food=constrain(pop[i].food-5,0,255);
  }
  avg_anger/=100;
  avg_fear/=100;
  avg_happiness/=100;
  avg_food/=100;
  avg_age/=100;
  if (rebellion>50) {
    pop[prez].age=101;
    prez=Elect();
    repression=0;
    tax=20;
    prez_deaths++;
  }
  if (tickcount%2000==0) {
    prez=Elect();
  }
  government president=government(pop[prez]);
  president.govern();
  if (tickcount%1000==0 && tickcount<=1000000) { //you can remove the max tickcount check if you want to keep it training forever
  Serial.print("tick: "); Serial.println(tickcount);
  Serial.print("treasury: "); Serial.println(treasury);
  Serial.print("tax: "); Serial.println(tax);
  Serial.print("repression: "); Serial.println(repression);
  Serial.print("avg_anger: "); Serial.println(avg_anger);
  Serial.print("avg_fear: "); Serial.println(avg_fear);
  Serial.print("avg_happiness: "); Serial.println(avg_happiness);
  Serial.print("avg_food: "); Serial.println(avg_food);
  Serial.print("avg_age: "); Serial.println(avg_age);
  Serial.print("president: "); Serial.println(prez);
  Serial.print("money supply: "); Serial.println(money_supply);
  Serial.print("food supply: "); Serial.println(food_supply);
  Serial.print("wants supply: "); Serial.println(wants_supply);
  Serial.print("president deaths: "); Serial.println(prez_deaths);
  prez_deaths=0;
  }
  tickcount++;
}
void setup() {
  randomSeed(esp_random());
  Serial.begin(115200);
  // put your setup code here, to run once:
  for (int i=0;i<100;i++) {
    pop[i]=person();
  }
}

void loop() {
  tick();
  // put your main code here, to run repeatedly:
}