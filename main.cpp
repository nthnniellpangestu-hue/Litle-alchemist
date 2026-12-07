#include <array>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <thread>

using namespace std;

const string RED = "\033[31m";
const string BLUE = "\033[34m";
const string RESET = "\033[0m";
const string GREEN = "\033[32m";

const int totalReq = 8;
const int totaltownsfolk = 12;
const int totalRow = 5;
const int totalCols = 3;
const int alchemistYep = 4;

int measure;
int score = 0;

string playerName;
string repeat;

void drawBanner() {

  cout << BLUE << R"(
      @@@@@@@@@@+     
       +@@@  @@@@@@@    
         @@     @@@@@   
         @@       @@@   
         @@      @@@    
         +@@  +@@@@     
        @@@@@@@@     @@@
@@@@@+    @@     @@@@@  
    @@@@@@+@ @@@@@      
          @@@@@         
      @@@@+@@ @@@@@@    
    @@@@  +@@      @@@@ 
 @@@@      @@+          
           +@@          
           +@@          
            @@@         )"
       << RESET << "\n \n";
}

void drawAlchemist() {
  cout << R"(@@@@@@M@M@@M@M@@@MB@@@d @@@@@@M@@@@M@@M@@M
@@@@MW@W@@MMWW@@@@@zw@@@@ @$@@@@@M@M@@@M@M
@@M@M@M@M@@@@@@@ @@@@ @@@ @@@ @WWW@MWM@MWM
@@@@@@@@MM@@@@  @@@W@@@@@@   @@@@@@W@@@@W@
@@@@@@@@@@@@@ @ @@@@@     @   @  @BM@M@@M@
@@MMM@@MM@@@@  @ @@@      @ @   @@@@@@@@@@
MM@@@MM@M@@/    @    @  @    @@@  @@@@@@@@
@@@@M@@@@M@ @@@   @ @@  @ @@  @@@@ @@M@@@@
@M@@@@@@@@@@ @  @@ @@@   @@  @ @@@ @@MMM@@
@@M@MM@@@ @   @ @@@@@ @@ @   @  @@ @@@@@@M
@WW@M@M@         @@@@@@ @  @   @ @@@@@M@@@
@MM@M@@@@ @    @@ @@@@@         @ @@M@WW@M
@@@@@@@C@   @   @     @@  @@@@ @@@@@@WWWW@
@MM@@@@@@@   @ @@   @@   @ @  @@@@MMWW@@@M
WW@@M@@@ @@@@@@@ @@   @  @@   @  @@@W@@MW@
MWM@@M@   @@@@  @ @@@@ @  @@@@   @@M@@@MM@
@@@@M@@@@ @     @  @   @ @   @@ @ @@WM@@@@
@@M@M@@        @ @@@  @@   @@ @@@  @@WW@M@
@@WW@@ @ @  @@  @  @    @   @@@   @ @@MW@M
@WW@@@       @@    @  @  @  @ @ @@@@ @@@MM
@MW@@     @  @       @@ @ @@   @@    @W@@@
@@@@ @@  @@     @  @ @@ @  @@    @@@ @@@@M
@@@ @ @   @ @    @@@ @@ @   @ @     @  @M@)"
       << "\n \n";
}

void drawRakyat() {
  cout << R"(@%#}(>+-           @ @           :=>([{%@@
%{}<^=           @*   @   @        ~>)]{%@
#[(*-        @@@ @@@ @@    @        :+)]{%
}]*-         @   @   @  @ @          :+)[#
[<+        @@   @@  @  @ @ @) @       -^]{
]>.        @    @  @ @ @@   @          =)]
(*        @@@         @@@   @ @  @     :<[
)*       @:   @ @@@       @@@  @       :^]
)=       @  @           @@ @@@@@       .*(
<=        @  @ @@   @    @@@ @@         ^(
)=          @  >@@@@   @@@@@ @ @        +)
(+              @@@@ @   @   }          +)
(+         @ @@@  @                     +(
(^.        @ @@ ^@     @@@  @@          +(
(*       @@ @  @@        @ @ @@ <@      *(
]>     @ @  @ @@@ @@     @  @ @  @@     >]
]^          @               @@ @   @   .^]
[>:     @@ @@  @@        @  @ @    @   -<[
})=   @@  @ (@ @@@@@ @ @@@@ @^@@@      =(}
#]*.  @@@    @~@@@ @@@ @@@@ @  @ @@   ->[#
%[)~   @       @@@@@@@@@@ )   @  @   :*(}%
@#]<~ @@      @ @@@@ @@@@  @@@      .*)[#@
@@#[^@ @    @@@@@@@ @@#@@@@@  @  @ @*)}#@@)"
       << "\n \n";
}

void clearDisp() { system("clear"); }

void theBeginning() {
  string story[] = {
      "Long ago, in a kingdom blessed by prosperity, peace reigned across the "
      "land.",

      "Its people lived in harmony, its harvests flourished, and its castles "
      "stood proudly against the passage of time.",

      "Yet, beneath the veil of tranquillity, a dreadful calamity began to "
      "stir.",

      "A mysterious plague swept across the kingdom, claiming the lives of "
      "countless souls.",
      "No physician could uncover its origin. No prayer could halt its "
      "advance.",

      "Even the finest healers of the royal court had failed.",

      "As despair consumed the kingdom, the King summoned the last hope of his "
      "realm.",

      "A young alchemist, entrusted with the ancient art of potion-making.",

      "Armed with knowledge, courage, and the secrets of forgotten alchemy, "
      "thou art commanded to heal the afflicted.",

      "But beware, for each passing day shall bring new trials and unforeseen "
      "calamities.",

      "Three days remain before the kingdom falls into ruin.",

      "Rise, Alchemist. The fate of the kingdom rests within thy hands."};

  int beginningStory = sizeof(story) / sizeof(story[0]);

  for (int i = 0; i < beginningStory; i++) {
    cout << "\n" << story[i] << ". . .\n";
    this_thread::sleep_for(chrono::seconds(3));

    if (i > 10) {
      cout << "\nPress enter to continue . . .";
      cin.get();
    }
  }
}

struct potions {
  int mililiter;
  int ratioMatrix[3];
};

potions potionsRecipe[totalRow]{
    150,       {3, 4, 3}, 120,       {5, 3, 2}, 200,
    {1, 6, 3}, 250,       {2, 4, 4}, 100,       {1, 3, 6},
};

struct PatientQuest {
  string ailment;
  string potionName;
  string townsfolkDialogue;
};

PatientQuest townsfolkRequests[totalReq] = {
    {"Deep Axe Gash", "Draught of Mending",
     "Blessings upon thee, master alchemist! I took a nasty gash from mine axe "
     "whilst chopping timber, and it will not cease bleeding. Hast thou a "
     "Draught of Mending to spare?"},
    {"Tainted Meat Poisoning", "Purifying Tincture",
     "Oh, good alchemist, pray help me! My belly burns like wildfire after "
     "eating tainted meat at the tavern. Brew me a Purifying Tincture, ere I "
     "perish!"},
    {"Mire Fever", "Sunfire Elixir",
     "Pardon the intrusion, healer. A foul chill hath seized my bones since "
     "the full moon, and I have scarce the strength to stand. Could thy "
     "Sunfire Elixir drive this fever away?"},
    {"Shadow Blight", "Elixir of Clarity",
     "Have mercy, wise alchemist! I wandered too close to the cursed woods, "
     "and now a dark mist clouds mine eyes. I beg of thee, craft me an Elixir "
     "of Clarity!"},
    {"Blacksmith Burns", "Frostleaf Salve",
     "Argh, by the stars, it stings! A stray spark from the forge scorched "
     "mine arms badly. Dost thou possess any Frostleaf Salve to soothe this "
     "fiery pain?"},
    {"Viper Bite", "Serpent's Antidote",
     "Quickly, good healer! A venomous viper struck mine ankle down by the "
     "river. My limbs grow heavy and numb—I need a Serpent's Antidote at "
     "once!"},
    {"Waking Slumber", "Starlight Tonic",
     "Good morrow, alchemist... *yawn*... I have not slept a wink in seven "
     "nights due to terrible nightmares. Pray, brew me a Starlight Tonic so I "
     "may finally rest."},
    {"Stone-Lung Cough", "Breezeblossom Brew",
     "*Cough, cough!* Forgive me, master. The dust from the deep mines hath "
     "choked my lungs, and each breath feels like swallowing glass. Might a "
     "Breezeblossom Brew clear my chest?"}};

string townsfolkName[totaltownsfolk] = {
    "Barnaby",  "Cedric", "Garrick", "Tobias", "Oswin",  "Aldric",
    "Beatrice", "Maeve",  "Isolde",  "Agnes",  "Rowena", "Edith"};

string alchemistDial[alchemistYep] = {
    "Aye, most gladly.", "Very well, with a glad heart.",
    "Right willingly, my liege.", "Tis a pleasure to oblige."};

string alchemistStart[alchemistYep] = {
    "Let us begin the brewing.", "Let us stoke the cauldron.",
    "To the cauldron then!", "So be it. Let the alchemy commence."};

string recipe[totalCols] = {"Moonpetals", "Shadowmoss", "Dragon's tear"};

int main() {

  srand(time(0));

  clearDisp();
  drawBanner();
  // theBeginning();
  clearDisp();
  drawRakyat();

  cout << "Eleanor : Hail and well met, seeker of the arcane arts; step forth "
          "and let thy newfound mastery of potion and stone begin! \n";
  cout << "Eleanor : What name dost thou bear, good traveler? \n";
  cout << "Press enter to continue . . . ";
  cin.get();

  clearDisp();
  drawAlchemist();
  cout << "I bear the name of ";
  cin >> playerName;

  clearDisp();
  drawRakyat();
  cout << "Eleanor : Splendid! " << playerName
       << ". Now, thy duty is to brew potions and mend the townsfolk. \n";
  cout << "Press enter to continue. . . ";
  cin.get();
  cin.get();

  bool playAgain = true;
  while (playAgain) {
    clearDisp();
    score = 0;

    cout << "Ready to tend the townsfolk, " << playerName << "?\n";
    cout << "Press enter to begin the day. . . ";
    cin.get();

    for (int dailyPatient = 1; dailyPatient <= 3; dailyPatient++) {

      clearDisp();

      int randReq = rand() % totalReq;
      int randName = rand() % totaltownsfolk;
      int randRecipe = rand() % totalRow;
      int randYep = rand() % alchemistYep;
      int randCols0 = rand() % totalCols;
      int randCols1 = rand() % totalCols;
      int randCols2 = rand() % totalCols;
      int input0 = 0;
      int input1 = 0;
      int input2 = 0;
      int targetMl = potionsRecipe[randRecipe].mililiter;

      drawBanner();

      cout << "Name : " << townsfolkName[randName] << "\n";
      cout << "Ailment : " << townsfolkRequests[randReq].ailment << "\n";
      cout << "Dialogue : " << townsfolkRequests[randReq].townsfolkDialogue
           << "\n";
      cout << "Potions : " << townsfolkRequests[randReq].potionName
           << "\n \n \n";
      cout << playerName << " : " << alchemistDial[randYep] << "\n";
      cout << playerName << " : " << alchemistStart[randYep] << "\n";
      cout << "Press enter to continue. . . \n \n";
      cin.get();

      cout << "BREW TIME! ! !\n";
      cout << "POTIONS NEEDED : " << townsfolkRequests[randReq].potionName
           << "\n";
      cout << "Alright! We require " << recipe[randCols0] << ", "
           << recipe[randCols1] << ", " << recipe[randCols2];

      cout << "in a " << potionsRecipe[randRecipe].mililiter
           << "ml, with a ratio of ";
      cout << potionsRecipe[randRecipe].ratioMatrix[0];
      cout << " : " << potionsRecipe[randRecipe].ratioMatrix[1];
      cout << " : " << potionsRecipe[randRecipe].ratioMatrix[2];
      cout << "\nPress Enter to start brewing. . . \n";
      cin.get();

      // usr in && main logic

      cout << "Enter Amount of " << recipe[randCols0] << " : ";
      cin >> input0;

      cout << "Enter Amount of " << recipe[randCols1] << " : ";
      cin >> input1;

      cout << "Enter Amount of " << recipe[randCols2] << " : ";
      cin >> input2;
      cin.ignore();

      int tempScore = input0 + input1 + input2;

      if (tempScore == targetMl) {
        score += 100;
        clearDisp();
        cout << GREEN << "\n Succes ! ! !\n" << RESET;
        cout << "Press enter to continue . . .";
        cin.get();
      } else {
        clearDisp();
        cout << RED << "\n Wrong ! ! ! \n" << RESET;
        cout << "Press enter to continue . . .";
        cin.get();
      };
    }

    if (score == 300) {
      drawRakyat();
      cout << "Eleanor : Most wondrous, Master Alchemist! Thou hast my "
              "gratitude for thine aid. \n";
    } else if (score == 200) {
      drawRakyat();
      cout << "Eleanor : Fret not, Master Alchemist. Thou hast done thy best. "
              "\n";
    } else if (score == 100) {
      drawRakyat();
      cout << "Eleanor : Think nothing of it, Good Alchemist. Thou didst try "
              "thine utmost. \n";
    } else {
      drawRakyat();
      cout << "Eleanor : No matter, Alchemist. Thou gavest it a noble try. \n";
    }

    cout << "\n \nEleanor : Shall we try again on the morrow, Master "
            "Alchemist?\n";
    cout << "do you want to continue? [y/n]...";

    cin >> repeat;

    if (!(repeat == "y" || repeat == "Y" || repeat == "yes" ||
          repeat == "Yes" || repeat == "YES")) {
      cin.ignore();
      playAgain = false;
    } else {
      playAgain = true;
    }
  }

  return 0;
}
