/*  questions.h  –  Question bank (5 categories × 3 difficulties × 10 Qs)  */
#pragma once
#include <Arduino.h>

// ── Data types ───────────────────────────────────────────────
struct Question {
  const char* text;
  const char* opts[4];   // a, b, c, d
  uint8_t     answer;    // 0-3
};

// ── Category names ───────────────────────────────────────────
static const char* CATEGORY_NAMES[5] = {
  "Computer Science",
  "Geography",
  "Geopolitics",
  "Sports",
  "General Knowledge"
};

// ── Difficulty names ─────────────────────────────────────────
static const char* DIFFICULTY_NAMES[3] = {"Easy", "Medium", "Hard"};

// ─────────────────────────────────────────────────────────────
//  COMPUTER SCIENCE
// ─────────────────────────────────────────────────────────────
static const Question CS_EASY[10] = {
  {"What does CPU stand for?",
   {"Central Process Unit","Central Processing Unit","Computer Personal Unit","Core Processing Utility"}, 1},
  {"Which language runs in a web browser?",
   {"Python","Java","JavaScript","C++"}, 2},
  {"What does HTML stand for?",
   {"Hyper Text Markup Language","High Text Machine Language","Hyper Transfer Mark Lang","Home Tool Markup Lang"}, 0},
  {"Binary number 1010 equals?",
   {"8","9","10","11"}, 2},
  {"What is RAM?",
   {"Read Access Memory","Random Access Memory","Run All Memory","Rapid Array Module"}, 1},
  {"Which is NOT a programming language?",
   {"Python","HTML","Java","Photoshop"}, 3},
  {"1 byte = how many bits?",
   {"4","16","8","32"}, 2},
  {"What does USB stand for?",
   {"Universal Serial Bus","Unified System Bridge","Universal System Block","Unique Serial Board"}, 0},
  {"Which company made Windows?",
   {"Apple","Google","Microsoft","IBM"}, 2},
  {"What is the internet address called?",
   {"URL","USB","UPS","URI"}, 0},
};

static const Question CS_MEDIUM[10] = {
  {"Which sorting algo is O(n log n) avg?",
   {"Bubble Sort","Selection Sort","Merge Sort","Insertion Sort"}, 2},
  {"What does OOP stand for?",
   {"Object Oriented Programming","Open Oriented Protocol","Outer Object Process","Object Oriented Protocol"}, 0},
  {"IPv4 address has how many bits?",
   {"16","32","64","128"}, 1},
  {"What does SQL stand for?",
   {"Structured Query Language","System Queue Language","Stored Query Logic","Standard Queue Lang"}, 0},
  {"Stack follows which principle?",
   {"FIFO","LILO","LIFO","FILO"}, 2},
  {"What is a compiler?",
   {"A text editor","Translates code to machine lang","A type of RAM","A network device"}, 1},
  {"Which protocol sends email?",
   {"HTTP","FTP","SMTP","SSH"}, 2},
  {"Linux kernel is written in?",
   {"Python","Java","C","Assembly"}, 2},
  {"What is recursion?",
   {"Loop with counter","Function calling itself","Array traversal","Memory allocation"}, 1},
  {"OSI model has how many layers?",
   {"5","6","7","8"}, 2},
};

static const Question CS_HARD[10] = {
  {"Time complexity of binary search?",
   {"O(n)","O(n^2)","O(log n)","O(n log n)"}, 2},
  {"Deadlock requires which condition?",
   {"Starvation","Circular Wait","Race Condition","Context Switch"}, 1},
  {"Which is NOT a NoSQL database?",
   {"MongoDB","Redis","PostgreSQL","Cassandra"}, 2},
  {"Dijkstra solves which problem?",
   {"Sorting","Shortest path","Max flow","Spanning tree"}, 1},
  {"What is a semaphore?",
   {"CPU register","Sync primitive","Memory page","Network packet"}, 1},
  {"HTTPS uses which port by default?",
   {"80","21","443","8080"}, 2},
  {"Which is a RISC architecture?",
   {"x86","ARM","IA-64","CISC"}, 1},
  {"Virtual memory technique is called?",
   {"Caching","Paging","Swapping","Segmentation"}, 1},
  {"CAP theorem: C stands for?",
   {"Concurrency","Consistency","Caching","Clustering"}, 1},
  {"git rebase vs merge: rebase does?",
   {"Creates a merge commit","Rewrites commit history","Deletes branches","Stashes changes"}, 1},
};

// ─────────────────────────────────────────────────────────────
//  GEOGRAPHY
// ─────────────────────────────────────────────────────────────
static const Question GEO_EASY[10] = {
  {"Capital of India?",
   {"Mumbai","Kolkata","New Delhi","Bangalore"}, 2},
  {"Largest ocean on Earth?",
   {"Atlantic","Indian","Arctic","Pacific"}, 3},
  {"Which continent is Egypt in?",
   {"Asia","Europe","Africa","South America"}, 2},
  {"Capital of France?",
   {"Berlin","Paris","Rome","Madrid"}, 1},
  {"River Nile is in which continent?",
   {"Asia","Africa","Europe","Australia"}, 1},
  {"Which is the smallest continent?",
   {"Europe","Antarctica","Australia","South America"}, 2},
  {"Mount Everest is in which range?",
   {"Alps","Andes","Himalayas","Rockies"}, 2},
  {"Capital of Japan?",
   {"Seoul","Tokyo","Beijing","Bangkok"}, 1},
  {"Sahara Desert is in?",
   {"Asia","Africa","Australia","Europe"}, 1},
  {"Amazon River is in?",
   {"Africa","Asia","North America","South America"}, 3},
};

static const Question GEO_MEDIUM[10] = {
  {"Which country has the most natural lakes?",
   {"USA","Russia","Canada","Brazil"}, 2},
  {"Deepest lake in the world?",
   {"Caspian Sea","Lake Superior","Lake Baikal","Lake Victoria"}, 2},
  {"Which strait separates Europe & Africa?",
   {"Strait of Hormuz","Strait of Gibraltar","Bering Strait","Malacca Strait"}, 1},
  {"Capital of Australia?",
   {"Sydney","Melbourne","Canberra","Brisbane"}, 2},
  {"Which country has the Yangtze River?",
   {"India","China","Russia","Vietnam"}, 1},
  {"Highest waterfall in the world?",
   {"Niagara","Victoria","Angel Falls","Iguazu"}, 2},
  {"Which desert is in South America?",
   {"Sahara","Gobi","Atacama","Kalahari"}, 2},
  {"Japan is located in which ocean?",
   {"Indian","Atlantic","Pacific","Arctic"}, 2},
  {"Capital of Brazil?",
   {"Rio de Janeiro","Sao Paulo","Brasilia","Salvador"}, 2},
  {"Which country owns Greenland?",
   {"USA","Canada","Denmark","Iceland"}, 2},
};

static const Question GEO_HARD[10] = {
  {"Lowest point on Earth's land surface?",
   {"Death Valley","Dead Sea","Mariana Trench","Lake Assal"}, 1},
  {"Which river flows through Baghdad?",
   {"Euphrates","Nile","Tigris","Indus"}, 2},
  {"Smallest country in Africa by area?",
   {"Gambia","Djibouti","Seychelles","Comoros"}, 0},
  {"Which country has most UNESCO sites?",
   {"China","Italy","Spain","Germany"}, 1},
  {"Strait of Malacca separates which?",
   {"Asia & Australia","Malay Peninsula & Sumatra","India & Sri Lanka","Java & Bali"}, 1},
  {"Mt Kilimanjaro is in?",
   {"Kenya","Uganda","Tanzania","Ethiopia"}, 2},
  {"Which sea is completely landlocked?",
   {"Red Sea","Aral Sea","Caspian Sea","Coral Sea"}, 2},
  {"Patagonia is located in?",
   {"Brazil","Chile/Argentina","Peru","Bolivia"}, 1},
  {"Phnom Penh is the capital of?",
   {"Laos","Vietnam","Thailand","Cambodia"}, 3},
  {"Which country has most time zones?",
   {"USA","Russia","China","France"}, 3},
};

// ─────────────────────────────────────────────────────────────
//  GEOPOLITICS
// ─────────────────────────────────────────────────────────────
static const Question GP_EASY[10] = {
  {"UN headquarters is in?",
   {"Geneva","Brussels","New York","Vienna"}, 2},
  {"NATO was founded in?",
   {"1939","1945","1949","1955"}, 2},
  {"How many permanent UNSC members?",
   {"3","5","7","10"}, 1},
  {"WHO is a branch of?",
   {"World Bank","IMF","United Nations","WTO"}, 2},
  {"Which country has veto power in UNSC?",
   {"India","Germany","Japan","France"}, 3},
  {"G7 is a group of how many nations?",
   {"5","6","7","8"}, 2},
  {"Cold War was between USA and?",
   {"China","Soviet Union","Germany","UK"}, 1},
  {"NATO stands for?",
   {"North Atlantic Treaty Org","North America Trade Org","National Alliance Treaty Org","Nordic Alliance Treaty Org"}, 0},
  {"Which body handles world trade disputes?",
   {"IMF","WTO","NATO","ASEAN"}, 1},
  {"EU headquarters is in?",
   {"Paris","Berlin","Brussels","Geneva"}, 2},
};

static const Question GP_MEDIUM[10] = {
  {"BRICS was originally formed by?",
   {"4 nations","5 nations","6 nations","7 nations"}, 1},
  {"Which country left the EU in 2020?",
   {"Norway","Switzerland","UK","Turkey"}, 2},
  {"ICC is located in?",
   {"Brussels","The Hague","Vienna","Geneva"}, 1},
  {"Which treaty banned nuclear weapons tests?",
   {"NPT","CTBT","START","INF Treaty"}, 1},
  {"ASEAN was founded in?",
   {"1967","1945","1975","1980"}, 0},
  {"Concept of Soft Power was coined by?",
   {"Nye","Kissinger","Waltz","Mearsheimer"}, 0},
  {"Which country is NOT in ASEAN?",
   {"Vietnam","Philippines","India","Indonesia"}, 2},
  {"Responsibility to Protect (R2P) adopted when?",
   {"1999","2001","2005","2010"}, 2},
  {"Quad comprises USA, India, Japan and?",
   {"UK","Australia","South Korea","France"}, 1},
  {"Which is the largest UN organ?",
   {"Security Council","Secretariat","General Assembly","ICJ"}, 2},
};

static const Question GP_HARD[10] = {
  {"Westphalian sovereignty concept dates to?",
   {"1543","1648","1789","1815"}, 1},
  {"Non-Aligned Movement founded in?",
   {"1955","1961","1945","1968"}, 1},
  {"Triffin Dilemma refers to?",
   {"Trade deficit paradox","Reserve currency dilemma","Nuclear deterrence","Democratic peace"}, 1},
  {"Which theory is Waltz associated with?",
   {"Liberal IR","Constructivism","Neorealism","Critical theory"}, 2},
  {"SCO was originally known as?",
   {"G8","Shanghai Five","CSTO","Tashkent Group"}, 1},
  {"R2P doctrine: 3rd pillar refers to?",
   {"Prevention","State responsibility","Timely decisive response","Rebuilding"}, 2},
  {"Which country hosts the Arctic Council HQ?",
   {"Norway","Canada","Russia","Denmark"}, 0},
  {"Doha Round of WTO began in?",
   {"1999","2001","2003","2005"}, 1},
  {"Monroe Doctrine (1823) declared?",
   {"US Pacific dominance","Americas off-limits to Europe","US nuclear policy","Open door in Asia"}, 1},
  {"Which treaty created the EU?",
   {"Rome Treaty","Amsterdam Treaty","Maastricht Treaty","Lisbon Treaty"}, 2},
};

// ─────────────────────────────────────────────────────────────
//  SPORTS
// ─────────────────────────────────────────────────────────────
static const Question SP_EASY[10] = {
  {"FIFA World Cup held every how many years?",
   {"2","3","4","5"}, 2},
  {"How many players in a cricket XI?",
   {"9","10","11","12"}, 2},
  {"Olympics held every how many years?",
   {"2","3","4","5"}, 2},
  {"Which sport uses a shuttlecock?",
   {"Tennis","Badminton","Squash","Volleyball"}, 1},
  {"How many points for a basketball field goal?",
   {"1","2","3","4"}, 1},
  {"Wimbledon is played on which surface?",
   {"Clay","Hard","Grass","Carpet"}, 2},
  {"How many holes in standard golf?",
   {"9","12","18","24"}, 2},
  {"Which country invented cricket?",
   {"Australia","India","England","South Africa"}, 2},
  {"How many rings in the Olympic symbol?",
   {"4","5","6","7"}, 1},
  {"A hat-trick in cricket means?",
   {"3 sixes","3 wickets in 3 balls","100 runs","5 wickets"}, 1},
};

static const Question SP_MEDIUM[10] = {
  {"Most Grand Slam titles (men tennis)?",
   {"Federer","Nadal","Djokovic","Sampras"}, 2},
  {"Which country won most FIFA World Cups?",
   {"Germany","Argentina","France","Brazil"}, 3},
  {"First cricket T20 World Cup won by?",
   {"Australia","India","Pakistan","West Indies"}, 2},
  {"100m world record holder (men)?",
   {"Carl Lewis","Asafa Powell","Usain Bolt","Yohan Blake"}, 2},
  {"NBA team with most championships?",
   {"Lakers","Bulls","Warriors","Celtics"}, 3},
  {"Ashes series is between which 2 countries?",
   {"SA & NZ","Ind & Pak","Eng & Aus","Win & Eng"}, 2},
  {"Tour de France is a race in which sport?",
   {"Running","Cycling","Swimming","Triathlon"}, 1},
  {"F1 constructor with most championships?",
   {"McLaren","Williams","Ferrari","Mercedes"}, 2},
  {"Highest score in ODI cricket by a team?",
   {"418","443","481","500"}, 2},
  {"Which country hosts the Masters golf?",
   {"UK","Australia","USA","Japan"}, 2},
};

static const Question SP_HARD[10] = {
  {"Fastest recorded tennis serve (km/h)?",
   {"229","239","249","263"}, 2},
  {"Only player to win all 4 Grand Slams same year?",
   {"Federer","Laver","Borg","Agassi"}, 1},
  {"Lowest score to win an F1 championship?",
   {"3 pts","7 pts","9 pts","13 pts"}, 1},
  {"Sachin Tendulkar's ODI centuries count?",
   {"41","49","50","100"}, 3},
  {"Which country won Rugby World Cup 2023?",
   {"New Zealand","South Africa","France","Ireland"}, 1},
  {"Highest ever Test cricket partnership?",
   {"624","664","576","713"}, 0},
  {"Michael Phelps won how many Olympic golds?",
   {"18","20","23","27"}, 2},
  {"FIFA Ballon d'Or 2023 winner?",
   {"Ronaldo","Haaland","Bellingham","Messi"}, 3},
  {"First country to host Summer Olympics twice?",
   {"France","UK","USA","Germany"}, 2},
  {"Fastest century in Test cricket (balls)?",
   {"54","56","70","76"}, 1},
};

// ─────────────────────────────────────────────────────────────
//  GENERAL KNOWLEDGE
// ─────────────────────────────────────────────────────────────
static const Question GK_EASY[10] = {
  {"Water's chemical formula?",
   {"H2O2","CO2","H2O","HO2"}, 2},
  {"How many colors in a rainbow?",
   {"5","6","7","8"}, 2},
  {"Which planet is closest to the Sun?",
   {"Venus","Mars","Earth","Mercury"}, 3},
  {"How many days in a leap year?",
   {"364","365","366","367"}, 2},
  {"Speed of light (approx km/s)?",
   {"100,000","200,000","300,000","400,000"}, 2},
  {"Largest planet in our solar system?",
   {"Saturn","Neptune","Uranus","Jupiter"}, 3},
  {"Human body has how many bones (adult)?",
   {"196","206","216","226"}, 1},
  {"Which gas do plants absorb?",
   {"Oxygen","Nitrogen","CO2","Hydrogen"}, 2},
  {"Sound travels fastest through?",
   {"Vacuum","Air","Water","Solids"}, 3},
  {"Currency of Japan?",
   {"Won","Yuan","Yen","Ringgit"}, 2},
};

static const Question GK_MEDIUM[10] = {
  {"Element symbol for Gold?",
   {"Go","Gd","Au","Ag"}, 2},
  {"Nearest galaxy to Milky Way?",
   {"Triangulum","Andromeda","Magellanic Cloud","Sombrero"}, 1},
  {"First element in periodic table?",
   {"Helium","Oxygen","Hydrogen","Lithium"}, 2},
  {"Light year measures?",
   {"Time","Distance","Speed","Brightness"}, 1},
  {"DNA stands for?",
   {"Deoxyribonucleic Acid","Di-Nitrogen Acid","Deoxynitrous Acid","Direct Nucleic Acid"}, 0},
  {"Largest organ in the human body?",
   {"Liver","Brain","Skin","Lungs"}, 2},
  {"Newton's second law: F=?",
   {"mv","ma","mg","mc2"}, 1},
  {"Which vitamin is produced by sunlight?",
   {"Vitamin A","Vitamin B12","Vitamin C","Vitamin D"}, 3},
  {"Archimedes Principle deals with?",
   {"Gravity","Buoyancy","Pressure","Density"}, 1},
  {"Big Bang occurred approx how many years ago?",
   {"4.5 billion","10 billion","13.8 billion","20 billion"}, 2},
};

static const Question GK_HARD[10] = {
  {"Schrödinger's equation describes?",
   {"Relativity","Quantum wave function","Thermodynamics","Electromagnetism"}, 1},
  {"Which particle gives mass to others?",
   {"Gluon","Higgs Boson","Photon","Neutrino"}, 1},
  {"Entropy is a concept from?",
   {"Mechanics","Optics","Thermodynamics","Quantum physics"}, 2},
  {"Half-life of Carbon-14?",
   {"1,000 yrs","3,700 yrs","5,730 yrs","10,000 yrs"}, 2},
  {"Avogadro's number is approx?",
   {"6.02×10^23","3.14×10^10","9.8×10^3","1.67×10^-27"}, 0},
  {"Which force holds nucleus together?",
   {"Electromagnetic","Gravity","Strong Nuclear","Weak Nuclear"}, 2},
  {"Speed of sound in air (m/s) at 20°C?",
   {"300","343","400","440"}, 1},
  {"Photoelectric effect was explained by?",
   {"Newton","Maxwell","Einstein","Bohr"}, 2},
  {"SI unit of electrical resistance?",
   {"Volt","Ampere","Farad","Ohm"}, 3},
  {"Which law relates pressure & volume of gas?",
   {"Charles's Law","Newton's Law","Boyle's Law","Faraday's Law"}, 2},
};

// ─────────────────────────────────────────────────────────────
//  Master question table [category][difficulty][question_idx]
// ─────────────────────────────────────────────────────────────
static const Question* Q_BANK[5][3] = {
  {CS_EASY,  CS_MEDIUM,  CS_HARD},
  {GEO_EASY, GEO_MEDIUM, GEO_HARD},
  {GP_EASY,  GP_MEDIUM,  GP_HARD},
  {SP_EASY,  SP_MEDIUM,  SP_HARD},
  {GK_EASY,  GK_MEDIUM,  GK_HARD},
};

// ── Fisher-Yates shuffle of QUESTIONS_PER_GAME indices ───────
#include "config.h"
inline void shuffle_questions(uint8_t* arr, uint8_t n) {
  for (uint8_t i = 0; i < n; i++) arr[i] = i;
  for (uint8_t i = n - 1; i > 0; i--) {
    uint8_t j = random(0, i + 1);
    uint8_t t = arr[i]; arr[i] = arr[j]; arr[j] = t;
  }
}

// ── Accessor ─────────────────────────────────────────────────
inline const Question* get_question(uint8_t cat, uint8_t diff, uint8_t idx) {
  return &Q_BANK[cat][diff][idx];
}
