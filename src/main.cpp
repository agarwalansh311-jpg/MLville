#include <Arduino.h>
unsigned short treasury=2000;
unsigned char tax=20;
unsigned char repression=0;
unsigned short avg_anger;
unsigned short avg_fear;
unsigned short avg_happiness;
unsigned short avg_food;
unsigned short avg_age;
unsigned char prez=0;
unsigned long long timer=0;
class person {
  public:
  unsigned short money;
  unsigned char food=255;
  unsigned char anger=0;
  unsigned char fear=0;
  unsigned char happiness=255;
  unsigned char age=18;
  unsigned char g_relations=0;
  signed char weight[75]={};
  person() { //use at start for random population
    money=random()%256;
    for (int i=0;i<sizeof(weight);i++) {
      weight[i]=(random()%256)-128;
    }
  }
  person(const person& p) {
    money=constrain(p.money+(random()%21)-10,0,256*256-1);
    happiness=constrain(p.happiness+(random()%21)-10,0,255);
    food=constrain(p.food+(random()%21)-10,0,255);
    anger=constrain(p.anger+(random()%21)-10,0,255);
    fear=constrain(p.fear+(random()%21)-10,0,255);
    for (int i=0;i<sizeof(weight);i++) {
      weight[i]=constrain(p.weight[i]+(random()%21)-10,-128,127);
    }
  }
  void decide() {
    unsigned char input[8]={(unsigned char)money/256,food,anger,fear,happiness,age,(unsigned char)50+tax,repression};
    unsigned char hidden[6]={};
    long out[3]={};
    int w=0;
    for (int h=0;h<6;h++) {
      for (int i=0;i<8;i++) {
        hidden[h]+=input[i]*weight[w];
        w++;
      }
      hidden[h]+=weight[w]*128;
      w++;
    }
    for (int o=0;o<3;o++) {
      for (int h=0;h<6;h++) {
        out[o]+=hidden[h]*weight[w];
        w++;
      }
      out[o]+=weight[w]*128;
      w++;
    }
    if (out[0]>0) { //go to work
      money+=100;
    }
    if (out[1]>0) { //run for office
      g_relations|=1;
    }
    if (out[2]>0) { //rebel
      g_relations|=2;
    } else {
      g_relations&=~2;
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
    unsigned char input[8]={(unsigned char)treasury/256,avg_food,avg_anger,avg_fear,avg_happiness,avg_age,(unsigned char)tax+50,repression};
    unsigned char hidden[6]={};
    long out[3]={};
    int w=0;
    for (int h=0;h<6;h++) {
      for (int i=0;i<8;i++) {
        hidden[h]+=input[i]*weight[w];
        w++;
      }
      hidden[h]+=weight[w]*128;
      w++;
    }
    for (int o=0;o<3;o++) {
      for (int h=0;h<6;h++) {
        out[o]+=hidden[h]*weight[w];
        w++;
      }
      out[o]+=weight[w]*128;
      w++;
    }
    if (out[0]>1L<<17 || out[0]<-(1L<<17)) { //people want to go to work/low treasury
      tax=constrain(tax+5*out[0]/abs(out[0]),0,255);
    }
    if (out[2]>0) { //people want to rebel
      repression=constrain(repression+10,0,255);
    } else if(repression>100) {
      repression=constrain(repression-20,0,255);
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
    unsigned long least_sum=~0LL;
    for (j=0; j<100; j++) {
      if (!(pop[j].g_relations&1)) continue;
      unsigned long sum=0;
      for (int w=0; w<75; w++) {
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
  avg_anger=0;
  avg_fear=0;
  avg_happiness=0;
  avg_food=0;
  avg_age=0;
  int rnd=random()%365;
  unsigned char rebellion=0;
  if (treasury>200+repression*20) {
    treasury-=200+repression*20;
  } else {
    pop[prez].age=101;
    prez=Elect();
  }
  for (int i=0;i<100;i++) {
    avg_anger+=pop[i].anger;
    avg_fear+=pop[i].fear;
    avg_happiness+=pop[i].happiness;
    avg_food+=pop[i].food;
    avg_age+=pop[i].age;
    if (pop[i].food<=5 && pop[i].money>50+tax) {
      pop[i].money-=50+tax;
      pop[i].food+=25;
      treasury+=tax;
    }
    if (pop[i].age>=100 || pop[i].food<=0 || pop[i].happiness<=0) {
      pop[i]=person(pop[random()%100]);
    }
    pop[i].decide();
    rebellion+=(pop[i].g_relations&2)/2;
    if (rnd==0) {
      pop[i].age++;
    }
    if (repression>100) {
      pop[i].fear=constrain(pop[i].fear+5,0,255);
      pop[i].anger=constrain(pop[i].anger+5,0,255);
      pop[i].happiness=constrain(pop[i].happiness-5,0,255);
    }
    if (tax>25) {
      pop[i].anger=constrain(pop[i].anger+5,0,255);
      pop[i].happiness=constrain(pop[i].happiness-5,0,255);
    }
    if (pop[i].happiness>150) {
      pop[i].anger=constrain(pop[i].anger-5,0,255);
      pop[i].fear=constrain(pop[i].fear-5,0,255);
    }
    if (pop[i].money>1000) {
      pop[i].happiness=constrain(pop[i].happiness+5,0,255);
      pop[i].fear=constrain(pop[i].fear-5,0,255);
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
  }
  if (millis()-timer>=86400000ULL) {
    timer=millis();
    prez=Elect();
  }
  government president=government(pop[prez]);
  president.govern();
  if (tickcount%1000==0) {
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