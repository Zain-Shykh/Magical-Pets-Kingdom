//M ZAIN  24i-3126   SE-A

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include<cstdlib>
#include<ctime>
#include<iostream>
#include<string>
#include<fstream>
using namespace std;
using namespace sf;
Music bgmusic;
Music fire;

//to setup basic attributes of text
void textsetup(Text& text, Font& font, string a, int x, int y) {
    text.setString(a);
    text.setPosition(x, y);
    text.setFont(font);
    text.setFillColor(Color(60, 60, 60));
    //text.Bold;
}
//to setup basic attributes of obstacles like placing them

void obstaclesetup(Sprite& s, int x, int y, float a = 0.2, float b = 0.2) {
    s.setPosition(x, y);
    s.setScale(a, b);
}
//function used in training to relocate the traps
void newobs(Sprite& s) {
    Vector2f pos = s.getPosition();
    if (pos.x > 800)
        s.setPosition(-100, pos.y);
    else if (pos.x < -100)
        s.setPosition(800, pos.y);
}
//function to check collision
bool  checktwocollision(Sprite& s, Sprite& wall) {
    if (wall.getGlobalBounds().intersects(s.getGlobalBounds()))
        return true;
    return false;
}
// function to take input and display name for player and guild
string inputname(RenderWindow& window, Font& font) {
    RectangleShape r(Vector2f(300,50));
    r.setPosition(100,100);
    r.setFillColor(Color::White);
    r.setFillColor(Color::Black);
    Texture hp;
    hp.loadFromFile("menu.png");
    Sprite home(hp);
    Vector2u s1 = hp.getSize();
    Vector2u s2 = window.getSize();
    float a = (float)s2.x / s1.x;
    float b = (float)s2.y / s1.y;
    home.setScale(a, b);
    Text t1,t2;
    textsetup(t2, font, "Enter name : ", 100, 70);
    string text = "                                     ";
    int idx=0;
    int num = 0;
    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)window.close();
            if (event.type == Event::KeyPressed && event.key.code == Keyboard::Enter) {
                return text;
            }
            if (event.type == Event::TextEntered && (event.text.unicode >= 'a' || event.text.unicode >= 'A') && (event.text.unicode <= 'z' || event.text.unicode <= 'Z') && num<=18) {
                text[idx] = (char)event.text.unicode;
                idx++;
                num++;
            }
        }
       
        window.clear();
        window.draw(home);
        window.draw(r);
        textsetup(t1, font, text, 100, 100);
        t1.setFillColor(Color::White);
        window.draw(t2);
        window.draw(t1);
        window.display();

    }
}
class pet {
protected:
    int hp;
    int damage;
    float speed;
    int def;
    bool stun;
    int id;
    Texture pettexture;
    Sprite petsprite;
    Clock timer;
    int level;
public:
    pet(int a, int b, float c, int d) {
        hp = a;
        damage = b;
        speed = c;
        def = d;
        stun = 0;
        level = 1;
    }
    //virtual void evolution() = 0;
    //OPerator overloading for evolving and new sprite for player
    virtual void operator()() = 0;
    //writing\reading data of pet
    void writepetdata(ofstream& outfile) {
        outfile << hp << " " << damage << " " << speed << " " << def << " " << stun << " " << id << " " << level << " " ;
    }
    void readpetdata(ifstream& infile) {
        infile >> hp >> damage >> speed >> def >> stun >> id >> level;
    }
    //basic attack
    void attack(pet*& opp) {
        if (stun == 0 && damage > opp->getdef())
            opp->sethp(opp->gethp() - (damage - opp->getdef()));
        else if (stun == 0 && damage < opp->getdef())
            opp->sethp(opp->gethp() - 2);
    }
    //update ststs of pet
    virtual void petstats(RenderWindow&window,Font&font) = 0;
    void increaselevel() {
        level++;
        hp += 5;
        damage += 2;
        def += 2;
        speed += 10;
        if (level == 5) {
            (*this)();
        }
    }
    //function to set scale
    void setscale(float x,float y) {
        petsprite.setScale(x,y);
    }
    float getspeed() {
        return speed;
    }
    int gethp() {
        return hp;
    }
    void setspeed(float a) {
        speed = a;
    }
    bool getstun() {
        return stun;
    }
    int getdef() {
        return def;
    }
    int getdamage() {
        return damage;
    }
    void sethp(int a) {
        hp = a;
    }
    void setdef(int a) {
        def = a;
    }
    void setstun(bool a) {
        stun = a;
    }
    //checking collision of pet 
    bool checkcollision(Sprite& s) {
        if (petsprite.getGlobalBounds().intersects(s.getGlobalBounds()))
            return false;
        return true;
    }
    //set and get positionm
    void setpos(int x,int y) {
        petsprite.setPosition(x, y);
    }
    Vector2f getpos() {
        return petsprite.getPosition();
    }
    //function to move pet
    void movepet(float x,float y) {
        petsprite.move(x, y);
    }
    //function to draw pet

    RenderWindow& printpet(RenderWindow& window) {
        window.draw(petsprite);
        return window;
    }
    float gettime() {
        /*cout << "speed : " << speed << endl;
        cout << "def : " << def << endl;
        cout << "HP : " << hp << endl;
        cout << "time : " << timer.getElapsedTime().asSeconds()<< endl;*/
        return timer.getElapsedTime().asSeconds();
    }
    int getid() {
        return id;
    }
    
    virtual void attack1(pet*& opp) = 0;
    virtual void attack2(pet*& opp) = 0;
    virtual void revive() = 0;
};
class dragon :public pet {
public:
    dragon() :pet(90, 30, 100, 20) {
        pettexture.loadFromFile("dragon.png");
        petsprite.setTexture(pettexture);
        petsprite.setScale(0.2, 0.2);
        id = 1;
    }
    // special attacks
    void attack1(pet*& opp) {
        if (stun == 0 and 50 > opp->getdef())
            opp->sethp(opp->gethp() - (50 - opp->getdef()));
        
    }
    void attack2(pet*& opp) {
        if (stun == 0) {
            opp->setstun(1);
            timer.restart();
        }
    }
    /*void evolution() {
        pettexture.loadFromFile("dragon2.png");
        petsprite.setTexture(pettexture);
    }*/
    void operator()() {
        pettexture.loadFromFile("dragon2.png");
        petsprite.setTexture(pettexture);
    }
    void petstats(RenderWindow& window, Font& font) {
        Text t1, t2, t3, t4, t5;
        setpos(50, 300);
        textsetup(t1, font, "HP : " + to_string(hp), 50, 400);
        textsetup(t2, font, "DEF : " + to_string(def), 50, 430);
        textsetup(t3, font, "Damage : " + to_string(damage), 50, 460);
        textsetup(t4, font, "Speed : " + to_string((int)speed), 50, 490);
        textsetup(t5, font, "Level : " + to_string(level), 50,520);
        window.draw(petsprite);
        window.draw(t1);
        window.draw(t2);
        window.draw(t3);
        window.draw(t4);
        window.draw(t5);
        return;
    }
    //reset hp after death
    void revive() {
        if (level == 1) {
            hp = 90;
            stun = 0;
        }
        else if (level == 2) {
            hp = 95;
            stun = 0;
        }
        else if (level >= 3) {
            hp = 100 + (5 * (level - 3));
            stun = 0;
        }
    }
    
};
class phoenix :public pet {
private:
    bool life;
public:
    phoenix() :pet(70, 15, 80, 35) {
        life = 1;
        pettexture.loadFromFile("phoenix.png");
        petsprite.setTexture(pettexture);
        petsprite.setScale(0.2, 0.2);
        id = 2;

    }
    /*void evolution() {
        pettexture.loadFromFile("phoenix2.png");
        petsprite.setTexture(pettexture);
    }*/
    void operator()() {
        pettexture.loadFromFile("phoenix2.png");
        petsprite.setTexture(pettexture);
    }
    void attack1(pet*& opp) {
        timer.restart();
        if (stun == 0) {
            hp+=15;
        }
        
    }
    void attack2(pet*& opp) {
        if (stun == 0) {
            if (hp <= 20 && life == 1) {
                if (level == 1) {
                    hp = 70;
                    life = 0;
                }
                else if (level == 2) {
                    hp = 75;
                    life = 0;
                }
                else if (level >= 3) {
                    hp = 80 + (5 * (level - 3));
                   
                    life = 0;
                }
            }
        }
    
    }
    void petstats(RenderWindow& window, Font& font) {
        Text t1, t2, t3, t4, t5;
        setpos(250, 300);

        textsetup(t1, font, "HP : " + to_string(hp), 250, 400);
        textsetup(t2, font, "DEF : " + to_string(def), 250, 430);
        textsetup(t3, font, "Damage : " + to_string(damage), 250, 460);
        textsetup(t4, font, "Speed : " + to_string((int)speed), 250, 490);
        textsetup(t5, font, "Level : " + to_string(level), 250, 520);
        window.draw(petsprite);
        window.draw(t1);
        window.draw(t2);
        window.draw(t3);
        window.draw(t4);
        window.draw(t5);
        return;
    }
    void revive() {
        if (level == 1) {
            hp = 70;
            stun = 0;
        }
        else if (level == 2) {
            hp = 75;
            stun = 0;
        }
        else if (level >= 3) {
            hp = 80 + (5 * (level - 3));
            stun = 0;
        }
    }
};
class unicorn :public pet {
public:
    unicorn() :pet(50, 22, 130, 20) {
        pettexture.loadFromFile("unicorn0.png");
        petsprite.setTexture(pettexture);
        petsprite.setScale(0.2, 0.2);
        id = 3;
    }
    void attack1(pet*& opp) {
        if (stun == 0) {
            def *= 2;
            timer.restart();
        }
    }
    void attack2(pet*& opp) {
        if (stun == 0) {
            speed *= 2;
            timer.restart();
        }

    }
   /* void evolution() {
        pettexture.loadFromFile("unicorn.png");
        petsprite.setTexture(pettexture);
        
    }*/
    void operator()() {
        pettexture.loadFromFile("unicorn.png");
        petsprite.setTexture(pettexture);

    }
    void petstats(RenderWindow& window, Font& font) {
        setpos(450, 300);

        Text t1, t2, t3, t4, t5;
        textsetup(t1, font, "HP : " + to_string(hp), 450, 400);
        textsetup(t2, font, "DEF : " + to_string(def), 450, 430);
        textsetup(t3, font, "Damage : " + to_string(damage), 450, 460);
        textsetup(t4, font, "Speed : " + to_string((int)speed), 450, 490);
        textsetup(t5, font, "Level : " + to_string(level), 450, 520);
        window.draw(petsprite);
        window.draw(t1);
        window.draw(t2);
        window.draw(t3);
        window.draw(t4);
        window.draw(t5);
        return;
    }
    void revive() {
        if (level == 1) {
            hp = 50;
            stun = 0;
        }
        else if (level == 2) {
            hp = 55;
            stun = 0;
        }
        else if (level >= 3) {
            hp = 60 + (5 * (level - 3));

            stun = 0;
        }
    }
};
class griffin :public pet {
public:
    griffin() :pet(75, 25, 110, 25) {
        pettexture.loadFromFile("griffin.png");
        petsprite.setTexture(pettexture);
        petsprite.setScale(0.2, 0.2);
        id = 4;
    }
    /*void evolution() {
        pettexture.loadFromFile("griffin2.png");
        petsprite.setTexture(pettexture);
    }*/
    void operator()() {
        pettexture.loadFromFile("griffin2.png");
        petsprite.setTexture(pettexture);
    }
    void attack1(pet*& opp) {
        if (stun == 0 and 45 > opp->getdef()) {
            opp->sethp(opp->gethp() - (45 - opp->getdef()));
        }
    }
    void attack2(pet*& opp) {
        if (stun == 0) {
            opp->setstun(1);
            timer.restart();
        }
        
    }
    void petstats(RenderWindow& window, Font& font) {
        Text t1, t2, t3, t4, t5;
        setpos(650, 300);

        textsetup(t1, font, "HP : " + to_string(hp), 650, 400);
        textsetup(t2, font, "DEF : " + to_string(def), 650, 430);
        textsetup(t3, font, "Dam: " + to_string(damage), 650, 460);
        textsetup(t4, font, "Spe: " + to_string((int)speed), 650, 490);
        textsetup(t5, font, "Level : " + to_string(level), 650, 520);
        window.draw(petsprite);
        window.draw(t1);
        window.draw(t2);
        window.draw(t3);
        window.draw(t4);
        window.draw(t5);
        return;
    }
    void revive() {
        if (level == 1) {
            hp = 75;
            stun = 0;
        }
        else if (level == 2) {
            hp = 80;
            stun = 0;
        }
        else if (level >= 3) {
            hp = 85 + (5 * (level - 3));
            stun = 0;
        }
    }
};

 class item{
     int price;
     int type;
     string name;
 public:
     item() {
         price = 100;
     }
     void setname(string a) {
         name = a;
     }
     string getname() {
         return name;
     }
     void settype(int a) {
         type = a;
     }
     int gettype() {
         return type;
     }
 };
 


class guild {
    string name;
    int wins;
    int lose;
    pet* petsinguild[4];
    string role[4];
public:
    guild() {
        wins = 0;
        lose = 0;
    }
    // reading writing guild info
    void writeguilddata(ofstream& outfile) {
        outfile << name << " " << wins << " " << lose << " " << role[0] << " " << role[1] << " " << role[2] << " " << role[3] << " ";
    }
    void readguilddata(ifstream& infile) {
        infile >> name >> wins >> lose >> role[0] >> role[1] >> role[2] >> role[3];
    }
    void setguildname(RenderWindow& window, Font& font) {
        name = inputname(window, font);
    }
    void addwin() {
        wins++;
    }
    void addlose() {
        lose++;
    }
    void guildstats(RenderWindow&window, Font&font) {
        Text t1,t2,t3,t4;
        textsetup(t1, font, "Name : " + name, 350, 100);
        textsetup(t2, font, "Trophies : " + to_string(wins), 350, 130);
        textsetup(t3, font, "Losses : " + to_string(lose), 350, 160);
        
        /*for (int i = 0;i < 4;i++) {
            petsinguild[i]->petstats(window, font);
        }*/
        Texture hp;
        hp.loadFromFile("menu.png");
        Sprite home(hp);
        Vector2u s1 = hp.getSize();
        Vector2u s2 = window.getSize();
        float a = (float)s2.x / s1.x;
        float b = (float)s2.y / s1.y;
        home.setScale(a, b);
        while (window.isOpen()) {
            Event event;
            while (window.pollEvent(event)) {
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num0)
                    return;

            }
            window.clear();
            window.draw(home);
            for (int i = 0;i < 4;i++) {
                petsinguild[i]->petstats(window, font);
            }
            
            window.draw(t1);
            window.draw(t2);
            window.draw(t3);
            window.display();
        }

    }
    // assigning roles
    void assignroles(RenderWindow&window,Font&font) {
        Texture hp;
        hp.loadFromFile("menu.png");
        Sprite home(hp);
        Vector2u s1 = hp.getSize();
        Vector2u s2 = window.getSize();
        float a = (float)s2.x / s1.x;
        float b = (float)s2.y / s1.y;
        home.setScale(a, b);
        int i = 0;
        bool flag1= true, flag2= true, flag3 = true,flag4=true;
        Text t1, t2, t3,t4,t5,t6,t7,t8;
        textsetup(t1, font, "A. tank", 100, 150);
        textsetup(t2, font, "B. healer", 100, 180);
        textsetup(t3, font, "C. attacker", 100, 210);
        textsetup(t8, font, "D. Supporter", 100, 240);
        textsetup(t4, font, "CHOOSE ROLE FOR DRAGON", 100, 100);
        textsetup(t5, font, "CHOOSE ROLE FOR UNICORN", 100, 100);
        textsetup(t6, font, "CHOOSE ROLE FOR PHEONIX", 100, 100);
        textsetup(t7, font, "CHOOSE ROLE FOR GRIFFIN", 100, 100);
        while (window.isOpen()) {
            Event event;
            while (window.pollEvent(event)) {
                if (i >= 4) return;
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::A) {
                    for (int a = 0;a < i;a++) {
                        if (role[a] == "tank") {
                            flag1 = false;
                            break;
                        }
                    }
                    if (flag1 == true) {
                        role[i] = "tank";
                        i++;
                    }
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::B) {
                    for (int a = 0;a < i;a++) {
                        if (role[a] == "healer") {
                            flag2 = false;
                            break;
                        }
                    }
                    if (flag2 == true) {
                        role[i] = "healer";
                        i++;
                    }
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::C) {
                    for (int a = 0;a < i;a++) {
                        if (role[a] == "attacker") {
                            flag3 = false;
                            break;
                        }
                    }
                    if (flag3 == true) {
                        role[i] = "attacker";
                        i++;
                    }
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::D) {
                    for (int a = 0;a < i;a++) {
                        if (role[a] == "supporter") {
                            flag4 = false;
                            break;
                        }
                    }
                    if (flag4 == true) {
                        role[i] = "supporter";
                        i++;
                    }
                }
            }
            
            window.clear();
            window.draw(home);
            if (i == 0) {
                window.draw(t4);
            }
            if (i == 1) {
                window.draw(t5);
            }
            if (i == 2) {
                window.draw(t6);
            }
            if (i == 3) {
                window.draw(t7);
            }
            window.draw(t1);
            window.draw(t2);
            window.draw(t3);
            window.draw(t8);
            window.display();
        }
    }
    pet** getguildpets() {
        return petsinguild;
    }
    void getpets(pet* playerpets[4]) {
        for (int i = 0;i < 4;i++) {
            petsinguild[i] = playerpets[i];
        }
    }
};
class player {
    string name;
    int coins;
     int mana;
     int heal;
     int buff;
     int shield;
    int trainingpts;
    pet* pets[4];
    guild* gptr;
    dragon d;
    unicorn u;
    griffin g;
    phoenix p;
    
public:
    player() {
        name = "";
        pets[0] = &d;
        pets[1] = &u;
        pets[2] = &g;
        pets[3] = &p;
        coins = 0;
        trainingpts = 0;
        gptr = NULL;
        
    }
    //reading eriting player data
    void writeplayerdata(ofstream&outfile ) {
        pet** ptr = pets;
        outfile << name <<" " << coins << " " << mana << " " << heal << " " << buff << " " << shield << " " << trainingpts << " ";
        if (gptr == NULL)
            outfile << 0 << " " << " ";
        else {
            outfile << 1 << " " << " ";
            gptr->writeguilddata(outfile);
        }
        for (int i = 0;i < 4;i++) {
            ptr[i]->writepetdata(outfile);
        }
    }
    void readplayerdata(ifstream& infile) {
        pet** ptr = pets;
        infile >> name >> coins >> mana >> heal >> buff >> shield >> trainingpts;
        bool check;
        infile >> check;
        if (check == 1) {
            createguild();
            gptr->readguilddata(infile);
        }
        for (int i = 0;i < 4;i++) {
            ptr[i]->readpetdata(infile);
        }
    }
    void win() {
        gptr->addwin();
    }
    void lose() {
        gptr->addlose();
    }
    void setname(RenderWindow&window,Font&font) {
        name = inputname(window, font);
    }
 
    int getpts() {
        return trainingpts;
    }
    void setpts(int a) {
         trainingpts=a;

    }
    
    void setcoins(int a) {
        coins = a;
    }
    int getcoins() {
        return coins;
    }
    pet** givepets() {
        return pets;
    }

    void setmana(int a) {
        mana = a;
    }
    void setbuff(int a) {
        buff = a;
    }
    void setshield(int a) {
        shield = a;
    }
    void setheal(int a) {
        heal = a;
    }
    int getmana() {
        return mana;
    }
    int getbuff() {
        return buff;
    }
    int getshield() {
        return shield;
    }
    int getheal() {
        return heal;
    }
    void displayitems(RenderWindow&window,Font&font) {
        Text t1, t2, t3, t4,t5,t6;
        Texture hp;
        hp.loadFromFile("inventory.png");
        Sprite home(hp);
        Vector2u s1 = hp.getSize();
        Vector2u s2 = window.getSize();
        float a = (float)s2.x / s1.x;
        float b = (float)s2.y / s1.y;
        home.setScale(a, b);
        textsetup(t1, font, "MANA POTION : "+to_string(mana), 50, 200);
        textsetup(t2, font, "HEALING POTION : " + to_string(heal), 50, 250);
        textsetup(t3, font, "BUFF POTION : " + to_string(buff), 50, 300);
        textsetup(t4, font, "SHIELD POTION : " + to_string(shield), 50, 350);
        textsetup(t5, font, "TRAINING POINTS : " + to_string(trainingpts), 50, 400);
        textsetup(t6, font, "COINS : " + to_string(coins), 50, 450);
        t1.setFillColor(Color::White);
        t2.setFillColor(Color::White);
        t3.setFillColor(Color::White);
        t4.setFillColor(Color::White);
        t5.setFillColor(Color::White);
        t6.setFillColor(Color::White);
        while (window.isOpen()) {
            Event event;
            while (window.pollEvent(event)) {
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num0)
                    return;
            }
            window.clear();
            window.draw(home);
            window.draw(t1);
            window.draw(t2);
            window.draw(t3);
            window.draw(t4);
            window.draw(t5);
            window.draw(t6);
            window.display();
        }
    }
    // function to check if guild is created
    bool haveguild() {
        if (gptr != NULL)return true;
        return false;
    }
    guild* getguild() {
        return gptr;
    }
    ~player() {
        delete gptr;
    }
    // create guild
    void createguild() {
        if (gptr != NULL)
            delete gptr;
        gptr = new guild;
    }
    //accessing all guild functions
    void guildfunc(RenderWindow&window,Font&font) {
        Texture hp;
        hp.loadFromFile("menu.png");
        Sprite home(hp);
        Vector2u s1 = hp.getSize();
        Vector2u s2 = window.getSize();
        float a = (float)s2.x / s1.x;
        float b = (float)s2.y / s1.y;
        home.setScale(a, b);
        Text t1, t2, t3, t4,t5;
        textsetup(t1, font, "0. return", 100, 100);
        textsetup(t2, font, "1. assign roles", 100, 130);
        textsetup(t4, font, "2. create guild", 100, 160);
        textsetup(t5, font, "3. Guild info", 100, 190);
       
        while (window.isOpen()) {
            Event event;
            while (window.pollEvent(event)) {
                if (event.KeyPressed && event.key.code == Keyboard::Num0)
                    return;
                if (event.KeyPressed && event.key.code == Keyboard::Num1) {
                    if(gptr!=NULL)
                    gptr->assignroles(window,font);
                }
                if (event.KeyPressed && event.key.code == Keyboard::Num2) {
                    createguild();
                    gptr->setguildname(window,font);
                    gptr->getpets(pets);
                }
                if (event.KeyPressed && event.key.code == Keyboard::Num3) {
                    if (gptr != NULL)
                    gptr->guildstats(window,font);
                }
            }
            window.clear();
            window.draw(home);
            window.draw(t1);
            window.draw(t2);
          
            window.draw(t4);
            window.draw(t5);
            window.display();
        }

    }
};





class battlearena {
    pet* aipets[4];
    dragon d;
    unicorn u;
    griffin g;
    phoenix p;
public:
    battlearena() {
        aipets[0] = &d;
        aipets[1] = &u;
        aipets[2] = &g;
        aipets[3] = &p;
        aipets[0]->setscale(-0.2, 0.2);
        aipets[1]->setscale(-0.2, 0.2);
        aipets[2]->setscale(-0.2, 0.2);
        aipets[3]->setscale(-0.2, 0.2);
    }
    // menu to access all battles
    void battlearenamenu(RenderWindow& window, Font& font,player*p) {
        
       
        Texture hp;
        hp.loadFromFile("menu.png");
        Sprite home(hp);
        Vector2u s1 = hp.getSize();
        Vector2u s2 = window.getSize();
        float a = (float)s2.x / s1.x;
        float b = (float)s2.y / s1.y;
        home.setScale(a, b);
        Text t1, t2, t3, t4;
        textsetup(t1, font, "0. return", 100, 100);
        textsetup(t2, font, "1. 1v1 Battle", 100, 130);
        textsetup(t3, font, "2. 2v2 Battle", 100, 160);
        textsetup(t4, font, "3. Guild War", 100, 190);
        while (window.isOpen()) {
            Event event;
            while (window.pollEvent(event)) {
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num0)
                    return;
                else if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num1) {
                    petselection(window, font, p, 1);
                    bgmusic.play();
                }
                else if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num2) {
                    petselection(window, font, p, 2);
                    bgmusic.play();
                }
                else if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num3) {
                    petselection(window, font, p, 3);
                    bgmusic.play();
                }

            }
            window.clear();
            window.draw(home);
            window.draw(t1);
            window.draw(t2);
            window.draw(t3);
            window.draw(t4);
            window.display();
        }
    }
    void petselection(RenderWindow& window, Font& font, player* p,int type) {
        bgmusic.stop();
        Music battlemusic;
        battlemusic.openFromFile("battlemusic.ogg");
        battlemusic.setLoop(true);
        battlemusic.play();
        Texture hp,w;
        hp.loadFromFile("menu.png");
        w.loadFromFile("win.png");
        Sprite home(hp),win(w);
        Vector2u s1 = hp.getSize();
        Vector2u s2 = window.getSize();
        float a = (float)s2.x / s1.x;
        float b = (float)s2.y / s1.y;
        home.setScale(a, b);
        Vector2u size1 = w.getSize();
        float x = (float)s2.x / size1.x;
        float y = (float)s2.y / size1.y;
        home.setScale(a, b);
        win.setScale(x,y);
        bool flag=false;
        srand(time(0));
        pet** pets = p->givepets();
        pets[0]->setpos(100, 300);
        pets[1]->setpos(300, 300);
        pets[2]->setpos(500, 300);
        pets[3]->setpos(700, 300);
        if (type == 3 && p->haveguild() == 0) return;

        if (type == 3 && p->haveguild()) {
            guild*g=p->getguild();
            pet**gpets=g->getguildpets();
            flag=guildbattle(window, font, p, gpets[0], gpets[1], gpets[2], gpets[3], aipets[0], aipets[1], aipets[2], aipets[3]);
            if (flag) {
                p->setcoins(p->getcoins() + 100);
                p->win();
            }
            else p->lose();
            reviveall(pets);
            return;
        }
        int enemy = rand() % 4;
        e2:
        int enemy2 = rand() % 4;
        if (enemy == enemy2) goto e2;
        
        int v2 = 0;
        bool startv2=false;
        window.clear();
        while (window.isOpen()) {
            Event event;
            while (window.pollEvent(event)) {
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num0)
                    return;
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::A) {
                    if (type == 1) {
                        flag=battle1v1(window, font, pets[0], aipets[enemy], p);
                        if (flag) {
                            p->setcoins(p->getcoins() + 100);
                        }
                    }
                    if (type == 2) {
                       
                        if (startv2 && v2!=0) {
                           flag= battle2v2(window, font, pets[v2], pets[0], aipets[enemy], aipets[enemy2], p);
                           if (flag) {
                               p->setcoins(p->getcoins() + 100);
                           }
                        }
                        else {
                            v2 = 0;
                            startv2 = true;
                        }
                    }
                    reviveall(pets);
                    window.clear();
                    pets[0]->setpos(100, 300);
                    pets[1]->setpos(300, 300);
                    pets[2]->setpos(500, 300);
                    pets[3]->setpos(700, 300);

                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::B) {
                    if (type == 1) {
                        flag=battle1v1(window, font, pets[1], aipets[enemy], p);
                        if (flag) {
                            p->setcoins(p->getcoins() + 100);
                        }
                    }
                    if (type == 2) {
                        if (startv2 && v2 != 1) {
                            flag=battle2v2(window, font, pets[v2], pets[1], aipets[enemy], aipets[enemy2], p);
                            if (flag) {
                                p->setcoins(p->getcoins() + 100);
                            }
                        }
                        else {
                            v2 = 1;
                            startv2 = true;
                        }
                    }
                    reviveall(pets);
                    window.clear();
                    pets[0]->setpos(100, 300);
                    pets[1]->setpos(300, 300);
                    pets[2]->setpos(500, 300);
                    pets[3]->setpos(700, 300);

                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::C) {
                    if (type == 1) {
                        flag=battle1v1(window, font, pets[2], aipets[enemy], p);
                        if (flag) {
                            p->setcoins(p->getcoins() + 100);
                        }
                    }
                    if (type == 2) {
                        if (startv2 && v2 != 2) {
                            flag=battle2v2(window, font, pets[v2], pets[2], aipets[enemy], aipets[enemy2], p);
                            if (flag) {
                                p->setcoins(p->getcoins() + 100);
                            }
                        }
                        else {
                            v2 = 2;
                            startv2 = true;
                        }
                    }
                    reviveall(pets);
                    window.clear();
                    pets[0]->setpos(100, 300);
                    pets[1]->setpos(300, 300);
                    pets[2]->setpos(500, 300);
                    pets[3]->setpos(700, 300);
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::D) {
                    if (type == 1) {
                        flag=battle1v1(window, font, pets[3], aipets[enemy], p);
                        if (flag) {
                            p->setcoins(p->getcoins() + 100);
                        }
                    }
                    if (type == 2) {
                        if (startv2 && v2 != 3) {
                            flag=battle2v2(window, font, pets[v2], pets[3], aipets[enemy], aipets[enemy], p);
                            if (flag) {
                                p->setcoins(p->getcoins() + 100);
                            }
                        }
                        else {
                            v2 = 3;
                            startv2 = true;
                        }
                    }
                    reviveall(pets);
                    window.clear();
                    pets[0]->setpos(100, 300);
                    pets[1]->setpos(300, 300);
                    pets[2]->setpos(500, 300);
                    pets[3]->setpos(700, 300);

                }
            }
            window.clear();
            
            window.draw(home);
            pets[0]->printpet(window);
            pets[1]->printpet(window);
            pets[2]->printpet(window);
            pets[3]->printpet(window);
            if (flag)
                window.draw(win);
            window.display();

        }
       
    }
    void reviveall(pet**pets) {
        pet** bots = aipets;
        for (int i = 0;i < 4;i++) {
            bots[i]->revive();
        }
        for (int i = 0;i < 4;i++) {
            pets[i]->revive();
        }
    }
    //for guild wars
    bool guildbattle(RenderWindow& window, Font& font, player* user, pet* p1, pet* p2, pet*p3,pet*p4,pet* e1, pet* e2,pet*e3,pet*e4 ) {
       
        pet* p = p1;
        pet* e = e1;
        int playing = 1;
        srand(time(0));
        int place = rand() % 2;
        int balldir, eballdir, itemtype;
        Text t1, t2, t3, t4;
        int aimove;
        Clock petmove, abilitytimer, eabilitytimer, aiattack, itemtimer, potiontimer,battletimer;
        bool useability = true, timedability1 = false, timedability2 = false, itemused = false;
        bool euseability = true, etimedability1 = false, etimedability2 = false, attack = false, eattack = false, potion = false;
        float distance = 0;
        float path = 200;
        p->setpos(100, 300);
        e->setpos(700, 300);
        Texture bg, obs, basicattack, item;
        basicattack.loadFromFile("ball.png");
        item.loadFromFile("potion.png");
        if(place==0)
        bg.loadFromFile("arena.png");
        else if(place==1)
            bg.loadFromFile("arena2.png");

        Sprite arena(bg), ball(basicattack), eball(basicattack), pup(item);

        FloatRect ballsize = ball.getLocalBounds();
        ball.setOrigin(ballsize.width / 2, ballsize.height / 2);

        ball.setScale(0.1, 0.1);
        FloatRect eballsize = eball.getLocalBounds();
        eball.setOrigin(eballsize.width / 2, eballsize.height / 2);

        eball.setScale(0.1, 0.1);

        Vector2u s1 = bg.getSize();
        Vector2u s2 = window.getSize();
        float a = (float)s2.x / s1.x;
        float b = (float)s2.y / s1.y;
        arena.setScale(a, b);
        obs.loadFromFile("stone.png");
        Sprite wall(obs), wall2(obs), wall3(obs), wall4(obs);
        obstaclesetup(wall, 600, 50, 0.5, 0.5);
        obstaclesetup(wall2, 600, 150, 0.5, 0.5);
        obstaclesetup(wall3, 300, 400, 0.5, 0.5);
        obstaclesetup(wall4, 300, 500, 0.5, 0.5);
        aiattack.restart();
        potiontimer.restart();
        battletimer.restart();
        while (window.isOpen()) {
            Event event;
            textsetup(t1, font, "HP " + to_string(p->gethp()), 50, 30);
            textsetup(t2, font, "HP " + to_string(e->gethp()), 700, 30);
            textsetup(t3, font, "Stun " + to_string(p->getstun()), 50, 60);
            textsetup(t4, font, "Stun " + to_string(e->getstun()), 700, 60);

            distance = petmove.restart().asSeconds();

            while (window.pollEvent(event)) {
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num0)
                    return false;
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num1) {
                    if(playing!=1 && p1->gethp()>0 && useability==true)
                    p = p1;
                    p->setpos(100, 300);
                    playing = 1;
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num2) {
                    if (playing != 2 && p2->gethp() > 0 && useability == true)
                        p = p2;
                    p->setpos(100, 300);

                    playing = 2;
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num3) {
                    if (playing != 3 && p3->gethp() > 0 && useability == true)
                        p = p3;
                    p->setpos(100, 300);

                    playing = 3;
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num4) {
                    if (playing != 4 && p4->gethp() > 0 && useability == true)
                        p = p4;
                    p->setpos(100, 300);
                    playing = 4;
                }

                if (event.type == Event::KeyPressed && event.key.code == Keyboard::G) {
                    if (potion == true) {
                        potiontimer.restart();
                        potion = false;
                        user->setheal(user->getheal() + 1);
                    }
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::T) {
                    if (user->getmana() >= 1 && itemused == false) {
                        user->setmana(user->getmana() - 1);
                        useability = true;
                    }
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Y) {
                    if (user->getbuff() >= 1 && itemused == false) {
                        user->setbuff(user->getbuff() - 1);
                        p->setspeed(p->getspeed() * 2);
                        itemused = true;
                        itemtype = 2;
                        itemtimer.restart();
                    }
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::U) {
                    if (user->getshield() >= 1 && itemused == false) {
                        user->setshield(user->getshield() - 1);
                        p->setdef(p->getdef() * 2);
                        itemused = true;
                        itemtype = 3;
                        itemtimer.restart();

                    }
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::I) {
                    if (user->getheal() >= 1 && itemused == false) {
                        user->setheal(user->getheal() - 1);
                        p->sethp(p->gethp() + 20);


                    }
                }

                if (event.type == Event::KeyPressed && event.key.code == Keyboard::P) {
                    if (attack == false && p->getstun() == 0) {
                        attack = true;
                        Vector2f pos1 = p->getpos();
                        Vector2f pos2 = e->getpos();
                        ball.setPosition(pos1);
                        fire.play();
                        if (pos1.x < pos2.x)
                            balldir = 1;
                        else balldir = -1;
                    }
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::K) {
                    if (useability == true) {
                        abilitytimer.restart();
                        if (p->getid() == 1) {
                            p->attack1(e);
                            useability = false;
                        }
                        if (p->getid() == 2 || p->getid() == 3) {
                            p->attack1(e);
                            useability = false;
                            timedability1 = true;
                        }
                        if (p->getid() == 4) {
                            p->attack1(e);
                            useability = false;
                        }

                    }
                }

                if (event.type == Event::KeyPressed && event.key.code == Keyboard::L) {
                    if (useability == true) {
                        abilitytimer.restart();

                        if ((p->getid() == 1 || p->getid() == 4)) {
                            p->attack2(e);
                            useability = false;
                            timedability2 = true;
                        }
                        if (p->getid() == 2) {
                            p->attack2(e);
                            useability = false;
                        }
                        if (p->getid() == 3) {
                            p->attack2(e);
                            useability = false;
                            timedability2 = true;
                        }
                    }
                }
                aimove = rand() % 3;
                
                if (aiattack.getElapsedTime().asSeconds() > 1) {
                    aiattack.restart();
                    if (aimove == 0) {
                        if (eattack == false && e->getstun() == 0) {
                            eattack = true;
                            Vector2f pos1 = p->getpos();
                            Vector2f pos2 = e->getpos();
                            eball.setPosition(pos2);
                            fire.play();

                            if (pos2.x < pos1.x)
                                eballdir = 1;
                            else eballdir = -1;
                        }
                    }
                    if (aimove == 1) {
                        if (euseability == true) {
                            eabilitytimer.restart();
                            if (e->getid() == 1) {
                                e->attack1(p);
                                euseability = false;
                            }
                            if (e->getid() == 2 || e->getid() == 3) {
                                e->attack1(p);
                                euseability = false;
                                etimedability1 = true;
                            }
                            if (e->getid() == 4 && path < 100) {
                                e->attack1(p);
                                euseability = false;
                            }

                        }
                        else {
                            if (eattack == false && e->getstun() == 0) {
                                eattack = true;
                                Vector2f pos1 = p->getpos();
                                Vector2f pos2 = e->getpos();
                                eball.setPosition(pos2);
                                fire.play();

                                if (pos2.x < pos1.x)
                                    eballdir = 1;
                                else eballdir = -1;
                            }
                        }

                    }
                    if (aimove == 2) {
                        if (euseability == true) {
                            eabilitytimer.restart();

                            if ((e->getid() == 1 || e->getid() == 4)) {
                                e->attack2(p);
                                euseability = false;
                                etimedability2 = true;
                            }
                            if (e->getid() == 2) {
                                e->attack2(p);
                                euseability = false;
                            }
                            if (e->getid() == 3) {
                                e->attack2(p);
                                euseability = false;
                                etimedability2 = true;
                            }
                        }
                        else {
                            if (eattack == false && e->getstun() == 0) {
                                eattack = true;
                                Vector2f pos1 = p->getpos();
                                Vector2f pos2 = e->getpos();
                                eball.setPosition(pos2);
                                fire.play();

                                if (pos2.x < pos1.x)
                                    eballdir = 1;
                                else eballdir = -1;
                            }
                        }
                    }
                }
            }
            if ((e1->gethp() <= 0 && e2->gethp() <= 0 && e3->gethp() <= 0 && e4->gethp() <= 0)) return true;
            if ((p1->gethp() <= 0 && p2->gethp() <= 0 && p3->gethp() <= 0 && p4->gethp() <= 0)) return false;
            if (e->gethp() <= 0) {
                e = e2;
                e->setpos(700, 300);
                if (e2->gethp() <= 0) {
                    e = e3;
                    e->setpos(700, 300);

                    if (e3->gethp() <= 0) {
                        e = e4;
                        e->setpos(700, 300);
                    }
                }
            }
            if (p->gethp() <= 0) {
                if (p1->gethp() > 0) {
                    p = p1;
                    p->setpos(100, 300);
                }
                else if (p2->gethp() > 0){
                    p = p2;
                p->setpos(100, 300);
            }
                else if (p3->gethp() > 0){
                    p = p3;
                p->setpos(100, 300);
            }
                else if (p4->gethp() > 0) {
                    p = p4;
                    p->setpos(100, 300);
                }
            }
            if (battletimer.getElapsedTime().asSeconds() > 120)
                return false;
            if (itemused == true) {
                if (itemtimer.getElapsedTime().asSeconds() > 5) {
                    if (itemtype == 2) {
                        p->setspeed(p->getspeed() / 2);
                        itemused = false;
                    }
                    if (itemtype == 3) {
                        p->setdef(p->getdef() / 2);
                        itemused = false;
                    }
                }
            }

           if (useability == false) {
                if (abilitytimer.getElapsedTime().asSeconds() >= 5)
                    useability = true;
            }
            if (euseability == false) {
                if (eabilitytimer.getElapsedTime().asSeconds() >= 5)
                    euseability = true;
            }
            if (timedability1 == true) {
                if (p->getid() == 2) {
                    if (p->gettime() >= 2.5) {
                        p->sethp(p->gethp() + 10);
                        timedability1 = false;
                    }
                }
                if (p->getid() == 3) {
                    if (p->gettime() >= 5) {
                        timedability1 = false;
                        p->setdef(p->getdef() / 2);
                    }

                }

            }
            if (etimedability1 == true) {
                if (e->getid() == 2) {
                    if (e->gettime() >= 2.5) {
                        e->sethp(e->gethp() + 10);
                        etimedability1 = false;
                    }
                }
                if (e->getid() == 3) {
                    if (e->gettime() >= 5) {
                        etimedability1 = false;
                        e->setdef(e->getdef() / 2);
                    }

                }

            }
            if (timedability2 == true) {

                if (p->getid() == 1 || p->getid() == 4) {
                    if (p->gettime() >= 5) {
                        timedability2 = false;
                        e->setstun(0);
                    }
                }
                if (p->getid() == 3) {
                    if (p->gettime() >= 5) {
                        timedability2 = false;
                        p->setspeed(p->getspeed() / 2);
                    }
                }
            }
            if (etimedability2 == true) {

                if (e->getid() == 1 || e->getid() == 4) {
                    if (e->gettime() >= 5) {
                        etimedability2 = false;
                        p->setstun(0);
                    }
                }
                if (e->getid() == 3) {
                    if (e->gettime() >= 5) {
                        etimedability2 = false;
                        e->setspeed(e->getspeed() / 2);
                    }
                }
            }
            Vector2f opp = p->getpos();
            Vector2f npp;
            if (Keyboard::isKeyPressed(Keyboard::W)) {
                p->movepet(0, -(p->getspeed() * distance));
            }

            else if (Keyboard::isKeyPressed(Keyboard::S)) {
                p->movepet(0, (p->getspeed() * distance));
            }
            else if (Keyboard::isKeyPressed(Keyboard::A)) {
                p->movepet(-(p->getspeed() * distance), 0);
            }
            else if (Keyboard::isKeyPressed(Keyboard::D)) {
                p->movepet((p->getspeed() * distance), 0);
            }
            npp = p->getpos();



            Vector2f oep = e->getpos();
            Vector2f nep;
            float path;
            path = sqrt(pow((npp.x - oep.x), 2) + pow((npp.y - oep.y), 2));
            if (path >= 400) {
                if (npp.x < oep.x)
                    e->movepet(-(e->getspeed() * distance), 0);
                if (npp.x >= oep.x)
                    e->movepet((e->getspeed() * distance), 0);
                if (npp.y > oep.y)
                    e->movepet(0, (e->getspeed() * distance));
                if (npp.y <= oep.y)
                    e->movepet(0, -(e->getspeed() * distance));
            }
            else if (path <= 200) {
                if (npp.x <= oep.x)
                    e->movepet((e->getspeed() * distance), 0);
                else 
                    e->movepet(-(e->getspeed() * distance), 0);
            }
            else {
                if (npp.y > oep.y)
                    e->movepet(0, (e->getspeed() * distance));
                if (npp.y <= oep.y)
                    e->movepet(0, -(e->getspeed() * distance));
            }





            nep = e->getpos();
            window.clear();
            window.draw(arena);
            window.draw(wall);
            window.draw(wall2);
            window.draw(wall3);
            window.draw(wall4);
            if (p->checkcollision(wall) && p->checkcollision(wall2) && p->checkcollision(wall3) && p->checkcollision(wall4)) {
                p->printpet(window);
                opp = npp;
            }
            else {
                p->setpos(opp.x, opp.y);
                //p->sethp(p->gethp() - 1);
                npp = p->getpos();
                p->printpet(window);
            }
            if (e->checkcollision(wall) && e->checkcollision(wall2) && e->checkcollision(wall3) && e->checkcollision(wall4)) {
                e->printpet(window);
                oep = nep;
            }
            else {
                e->setpos(oep.x, oep.y);
                //e->sethp(e->gethp() - 1);
                e->printpet(window);
                nep = p->getpos();
            }
            if (attack == true) {
                window.draw(ball);

                ball.move(distance * 400 * balldir, 0);


                Vector2f ballpos = ball.getPosition();
                if (!e->checkcollision(ball)) {
                    p->attack(e);
                    attack = false;
                }
                if (ballpos.x > 800 || ballpos.x < 0)
                    attack = false;

                if (checktwocollision(ball, wall) || checktwocollision(ball, wall2) || checktwocollision(ball, wall3) || checktwocollision(ball, wall4))
                    attack = false;


            }
            if (eattack == true) {
                window.draw(eball);

                eball.move(distance * 400 * eballdir, 0);


                Vector2f eballpos = eball.getPosition();
                if (!p->checkcollision(eball)) {
                    e->attack(p);
                    eattack = false;
                }
                if (eballpos.x > 800 || eballpos.x < 0)
                    eattack = false;

                if (checktwocollision(eball, wall) || checktwocollision(eball, wall2) || checktwocollision(eball, wall3) || checktwocollision(eball, wall4))
                    eattack = false;


            }


            if (potiontimer.getElapsedTime().asSeconds() >= 10) {
                if (potion == false) {
                    pup.setScale(0.1, 0.1);
                    int x = rand() % 800;
                    int y = rand() % 600;
                    pup.setPosition(x, y);
                    window.draw(pup);
                    potion = true;
                }
                else window.draw(pup);

            }

            window.draw(t1);
            window.draw(t2);
            window.draw(t3);
            window.draw(t4);
            window.display();
        }
    }
    //for 2v2 battle
    bool battle2v2(RenderWindow& window, Font& font, pet* p, pet* p1, pet* e, pet* e1, player* user) {
        
        srand(time(0));
        int place = rand() % 2;
        int playing = 1;
        int balldir, eballdir, itemtype;
        Text t1, t2, t3, t4,t5;
        int aimove;
        Clock petmove, abilitytimer, eabilitytimer, aiattack, itemtimer, potiontimer,battletimer;
        bool useability = true, timedability1 = false, timedability2 = false, itemused = false;
        bool euseability = true, etimedability1 = false, etimedability2 = false, attack = false, eattack = false, potion = false;
        float distance = 0;
        float path = 200;
        p->setpos(100, 300);
        e->setpos(700, 300);
        Texture bg, obs, basicattack, item;
        basicattack.loadFromFile("ball.png");
        item.loadFromFile("potion.png");
        if(place==0)
        bg.loadFromFile("arena.png");
        else if(place==1)
            bg.loadFromFile("arena2.png");

        Sprite arena(bg), ball(basicattack), eball(basicattack), pup(item);

        FloatRect ballsize = ball.getLocalBounds();
        ball.setOrigin(ballsize.width / 2, ballsize.height / 2);

        ball.setScale(0.1, 0.1);
        FloatRect eballsize = eball.getLocalBounds();
        eball.setOrigin(eballsize.width / 2, eballsize.height / 2);

        eball.setScale(0.1, 0.1);

        Vector2u s1 = bg.getSize();
        Vector2u s2 = window.getSize();
        float a = (float)s2.x / s1.x;
        float b = (float)s2.y / s1.y;
        arena.setScale(a, b);
        obs.loadFromFile("stone.png");
        Sprite wall(obs), wall2(obs), wall3(obs), wall4(obs);
        obstaclesetup(wall, 600, 50, 0.5, 0.5);
        obstaclesetup(wall2, 600, 150, 0.5, 0.5);
        obstaclesetup(wall3, 300, 400, 0.5, 0.5);
        obstaclesetup(wall4, 300, 500, 0.5, 0.5);
        aiattack.restart();
        potiontimer.restart();
        battletimer.restart();
        while (window.isOpen()) {
            
            Event event;
            textsetup(t1, font, "HP " + to_string(p->gethp()), 50, 30);
            textsetup(t2, font, "HP " + to_string(e->gethp()), 700, 30);
            textsetup(t3, font, "Stun " + to_string(p->getstun()), 50, 60);
            textsetup(t4, font, "Stun " + to_string(e->getstun()), 700, 60);

            distance = petmove.restart().asSeconds();

            while (window.pollEvent(event)) {
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num0)
                    return false;
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num1) {
                    if (playing != 1 && p1->gethp()>=0 && useability==true) {
                        swap(p, p1);
                        playing = 1;
                        p->setpos(100, 300);
                    }
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num2) {
                    if (playing != 2 && p1->gethp() >= 0 && useability==true) {
                        swap(p, p1);
                        playing = 2;
                        p->setpos(100, 300);
                    }
                }
                    if (event.type == Event::KeyPressed && event.key.code == Keyboard::G) {
                        if (potion == true) {
                            potiontimer.restart();
                            potion = false;
                            user->setheal(user->getheal() + 1);
                        }
                    }
                    if (event.type == Event::KeyPressed && event.key.code == Keyboard::T) {
                        if (user->getmana() >= 1 && itemused == false) {
                            user->setmana(user->getmana() - 1);
                            useability = true;
                        }
                    }
                    if (event.type == Event::KeyPressed && event.key.code == Keyboard::Y) {
                        if (user->getbuff() >= 1 && itemused == false) {
                            user->setbuff(user->getbuff() - 1);
                            p->setspeed(p->getspeed() * 2);
                            itemused = true;
                            itemtype = 2;
                            itemtimer.restart();
                        }
                    }
                    if (event.type == Event::KeyPressed && event.key.code == Keyboard::U) {
                        if (user->getshield() >= 1 && itemused == false) {
                            user->setshield(user->getshield() - 1);
                            p->setdef(p->getdef() * 2);
                            itemused = true;
                            itemtype = 3;
                            itemtimer.restart();

                        }
                    }
                    if (event.type == Event::KeyPressed && event.key.code == Keyboard::I) {
                        if (user->getheal() >= 1 && itemused == false) {
                            user->setheal(user->getheal() - 1);
                            p->sethp(p->gethp() + 20);


                        }
                    }

                    if (event.type == Event::KeyPressed && event.key.code == Keyboard::P) {
                        if (attack == false && p->getstun() == 0) {
                            attack = true;
                            Vector2f pos1 = p->getpos();
                            Vector2f pos2 = e->getpos();
                            ball.setPosition(pos1);
                            fire.play();
                            if (pos1.x < pos2.x)
                                balldir = 1;
                            else balldir = -1;
                        }
                    }
                    if (event.type == Event::KeyPressed && event.key.code == Keyboard::K) {
                        if (useability == true) {
                            abilitytimer.restart();
                            if (p->getid() == 1) {
                                p->attack1(e);
                                useability = false;
                            }
                            if (p->getid() == 2 || p->getid() == 3) {
                                p->attack1(e);
                                useability = false;
                                timedability1 = true;
                            }
                            if (p->getid() == 4) {
                                p->attack1(e);
                                useability = false;
                            }

                        }
                    }

                    if (event.type == Event::KeyPressed && event.key.code == Keyboard::L) {
                        if (useability == true) {
                            abilitytimer.restart();

                            if ((p->getid() == 1 || p->getid() == 4)) {
                                p->attack2(e);
                                useability = false;
                                timedability2 = true;
                            }
                            if (p->getid() == 2) {
                                p->attack2(e);
                                useability = false;
                            }
                            if (p->getid() == 3) {
                                p->attack2(e);
                                useability = false;
                                timedability2 = true;
                            }
                        }
                    }
                    aimove = rand() % 3;
                    
                    if (aiattack.getElapsedTime().asSeconds() > 1) {
                        aiattack.restart();
                        if (aimove == 0) {
                            if (eattack == false && e->getstun() == 0) {
                                eattack = true;
                                Vector2f pos1 = p->getpos();
                                Vector2f pos2 = e->getpos();
                                eball.setPosition(pos2);
                                fire.play();
                                if (pos2.x < pos1.x)
                                    eballdir = 1;
                                else eballdir = -1;
                            }
                        }
                        if (aimove == 1) {
                            if (euseability == true) {
                                eabilitytimer.restart();
                                if (e->getid() == 1) {
                                    e->attack1(p);
                                    euseability = false;
                                }
                                if (e->getid() == 2 || e->getid() == 3) {
                                    e->attack1(p);
                                    euseability = false;
                                    etimedability1 = true;
                                }
                                if (e->getid() == 4 && path < 100) {
                                    e->attack1(p);
                                    euseability = false;
                                }

                            }
                            else {
                                if (eattack == false && e->getstun() == 0) {
                                    eattack = true;
                                    Vector2f pos1 = p->getpos();
                                    Vector2f pos2 = e->getpos();
                                    fire.play();
                                    eball.setPosition(pos2);
                                    if (pos2.x < pos1.x)
                                        eballdir = 1;
                                    else eballdir = -1;
                                }
                            }

                        }
                        if (aimove == 2) {
                            if (euseability == true) {
                                eabilitytimer.restart();

                                if ((e->getid() == 1 || e->getid() == 4)) {
                                    e->attack2(p);
                                    euseability = false;
                                    etimedability2 = true;
                                }
                                if (e->getid() == 2) {
                                    e->attack2(p);
                                    euseability = false;
                                }
                                if (e->getid() == 3) {
                                    e->attack2(p);
                                    euseability = false;
                                    etimedability2 = true;
                                }
                            }
                            else {
                                if (eattack == false && e->getstun() == 0) {
                                    eattack = true;
                                    Vector2f pos1 = p->getpos();
                                    Vector2f pos2 = e->getpos();
                                    eball.setPosition(pos2);
                                    fire.play();

                                    if (pos2.x < pos1.x)
                                        eballdir = 1;
                                    else eballdir = -1;
                                }
                            }
                        }
                    }
                
            }
            if (e->gethp() <= 0 && e1->gethp()<=0) return true;
            if ((p->gethp() <= 0 && p1->gethp() <= 0)) return false;
            if (battletimer.getElapsedTime().asSeconds() > 90) return false;
            if (p->gethp() <= 0) {
                swap(p, p1);
                p->setpos(100, 300);
            }
            if (e->gethp() <= 0) {
                swap(e, e1);
                e->setpos(700, 300);
            }
                    if (itemused == true) {
                        if (itemtimer.getElapsedTime().asSeconds() > 5) {
                            if (itemtype == 2) {
                                p->setspeed(p->getspeed() / 2);
                                itemused = false;
                            }
                            if (itemtype == 3) {
                                p->setdef(p->getdef() / 2);
                                itemused = false;
                            }
                        }
                    }

                    if (useability == false) {
                        if (abilitytimer.getElapsedTime().asSeconds() >= 5)
                            useability = true;
                    }
                    if (euseability == false) {
                        if (eabilitytimer.getElapsedTime().asSeconds() >= 5)
                            euseability = true;
                    }
                    if (timedability1 == true) {
                        if (p->getid() == 2) {
                            if (p->gettime() >= 2.5) {
                                p->sethp(p->gethp() + 10);
                                timedability1 = false;
                            }
                        }
                        if (p->getid() == 3) {
                            if (p->gettime() >= 5) {
                                timedability1 = false;
                                p->setdef(p->getdef() / 2);
                            }

                        }

                    }
                    if (etimedability1 == true) {
                        if (e->getid() == 2) {
                            if (e->gettime() >= 2.5) {
                                e->sethp(e->gethp() + 10);
                                etimedability1 = false;
                            }
                        }
                        if (e->getid() == 3) {
                            if (e->gettime() >= 5) {
                                etimedability1 = false;
                                e->setdef(e->getdef() / 2);
                            }

                        }

                    }
                    if (timedability2 == true) {

                        if (p->getid() == 1 || p->getid() == 4) {
                            if (p->gettime() >= 5) {
                                timedability2 = false;
                                e->setstun(0);
                            }
                        }
                        if (p->getid() == 3) {
                            if (p->gettime() >= 5) {
                                timedability2 = false;
                                p->setspeed(p->getspeed() / 2);
                            }
                        }
                    }
                    if (etimedability2 == true) {

                        if (e->getid() == 1 || e->getid() == 4) {
                            if (e->gettime() >= 5) {
                                etimedability2 = false;
                                p->setstun(0);
                            }
                        }
                        if (e->getid() == 3) {
                            if (e->gettime() >= 5) {
                                etimedability2 = false;
                                e->setspeed(e->getspeed() / 2);
                            }
                        }
                    }
                    Vector2f opp = p->getpos();
                    Vector2f npp;
                    if (Keyboard::isKeyPressed(Keyboard::W)) {
                        p->movepet(0, -(p->getspeed() * distance));
                    }

                    else if (Keyboard::isKeyPressed(Keyboard::S)) {
                        p->movepet(0, (p->getspeed() * distance));
                    }
                    else if (Keyboard::isKeyPressed(Keyboard::A)) {
                        p->movepet(-(p->getspeed() * distance), 0);
                    }
                    else if (Keyboard::isKeyPressed(Keyboard::D)) {
                        p->movepet((p->getspeed() * distance), 0);
                    }
                    npp = p->getpos();



                    Vector2f oep = e->getpos();
                    Vector2f nep;
                    float path;
                    path = sqrt(pow((npp.x - oep.x), 2) + pow((npp.y - oep.y), 2));
                    if (path >= 400) {
                        if (npp.x < oep.x)
                            e->movepet(-(e->getspeed() * distance), 0);
                        if (npp.x >= oep.x)
                            e->movepet((e->getspeed() * distance), 0);
                        if (npp.y > oep.y)
                            e->movepet(0, (e->getspeed() * distance));
                        if (npp.y <= oep.y)
                            e->movepet(0, -(e->getspeed() * distance));
                    }
                    else if (path <= 200) {
                        if (npp.x < oep.x)
                            e->movepet((e->getspeed() * distance), 0);
                        if (npp.x >= oep.x)
                            e->movepet(-(e->getspeed() * distance), 0);
                    }
                    else {
                        if (npp.y > oep.y)
                            e->movepet(0, (e->getspeed() * distance));
                        if (npp.y <= oep.y)
                            e->movepet(0, -(e->getspeed() * distance));
                    }





                    nep = e->getpos();
                    
                    window.clear();
                    window.draw(arena);
                    window.draw(wall);
                    window.draw(wall2);
                    window.draw(wall3);
                    window.draw(wall4);
                    if (p->checkcollision(wall) && p->checkcollision(wall2) && p->checkcollision(wall3) && p->checkcollision(wall4)) {
                        p->printpet(window);
                        opp = npp;
                    }
                    else {
                        p->setpos(opp.x, opp.y);
                        //p->sethp(p->gethp() - 1);
                        npp = p->getpos();
                        p->printpet(window);
                    }
                    if (e->checkcollision(wall) && e->checkcollision(wall2) && e->checkcollision(wall3) && e->checkcollision(wall4)) {
                        e->printpet(window);
                        oep = nep;
                    }
                    else {
                        e->setpos(oep.x, oep.y);
                        //e->sethp(e->gethp() - 1);
                        e->printpet(window);
                        nep = p->getpos();
                    }
                    if (attack == true) {
                        window.draw(ball);

                        ball.move(distance * 400 * balldir, 0);


                        Vector2f ballpos = ball.getPosition();
                        if (!e->checkcollision(ball)) {
                            p->attack(e);
                            attack = false;
                        }
                        if (ballpos.x > 800 || ballpos.x < 0)
                            attack = false;

                        if (checktwocollision(ball, wall) || checktwocollision(ball, wall2) || checktwocollision(ball, wall3) || checktwocollision(ball, wall4))
                            attack = false;


                    }
                    if (eattack == true) {
                        window.draw(eball);

                        eball.move(distance * 400 * eballdir, 0);


                        Vector2f eballpos = eball.getPosition();
                        if (!p->checkcollision(eball)) {
                            e->attack(p);
                            eattack = false;
                        }
                        if (eballpos.x > 800 || eballpos.x < 0)
                            eattack = false;

                        if (checktwocollision(eball, wall) || checktwocollision(eball, wall2) || checktwocollision(eball, wall3) || checktwocollision(eball, wall4))
                            eattack = false;


                    }


                    if (potiontimer.getElapsedTime().asSeconds() >= 10) {
                        if (potion == false) {
                            pup.setScale(0.1, 0.1);
                            int x = rand() % 800;
                            int y = rand() % 600;
                            pup.setPosition(x, y);
                            window.draw(pup);
                            potion = true;
                        }
                        else window.draw(pup);

                    }
                    textsetup(t5, font, "Time : " + to_string(battletimer.getElapsedTime().asSeconds()), 300, 50);
                    window.draw(t1);
                    window.draw(t2);
                    window.draw(t3);
                    window.draw(t4);
                    window.draw(t5);
                    window.display();
                
            }
        }
    //for 1v1 battle
    bool battle1v1(RenderWindow& window, Font& font, pet* p, pet* e,player*user) {

        //all variables required for baattle
        srand(time(0));
        int place = rand() % 2;
        int balldir,eballdir,itemtype;
        Text t1, t2,t3,t4,t5;
        int aimove;
        Clock petmove,abilitytimer, eabilitytimer,aiattack,itemtimer,potiontimer,battletimer;
        bool useability = true, timedability1 = false, timedability2 = false, itemused = false;
        bool euseability = true, etimedability1 = false, etimedability2 = false,  attack=false,eattack=false,potion=false;
        float distance = 0;
        float path=200;
        p->setpos(100, 300);
        e->setpos(700, 300);
        //loading all textures
        Texture bg, obs,basicattack,item;
        basicattack.loadFromFile("ball.png");
        item.loadFromFile("potion.png");
        if(place==0)
        bg.loadFromFile("arena.png");
        else if(place==1)
            bg.loadFromFile("arena2.png");

        Sprite arena(bg),ball(basicattack),eball(basicattack),pup(item);
        
        FloatRect ballsize = ball.getLocalBounds();
        ball.setOrigin(ballsize.width / 2, ballsize.height / 2);
        
        ball.setScale(0.1, 0.1);
        FloatRect eballsize = eball.getLocalBounds();
        eball.setOrigin(eballsize.width / 2, eballsize.height / 2);
        
        eball.setScale(0.1, 0.1);
        
        Vector2u s1 = bg.getSize();
        Vector2u s2 = window.getSize();
        float a = (float)s2.x / s1.x;
        float b = (float)s2.y / s1.y;
        arena.setScale(a, b);
        obs.loadFromFile("stone.png");
        Sprite wall(obs), wall2(obs), wall3(obs), wall4(obs);
        obstaclesetup(wall, 600, 50, 0.5, 0.5);
        obstaclesetup(wall2, 600, 150, 0.5, 0.5);
        obstaclesetup(wall3, 300, 400, 0.5, 0.5);
        obstaclesetup(wall4, 300, 500, 0.5, 0.5);
        aiattack.restart();
        potiontimer.restart();
        battletimer.restart();
        // starting battle
        while (window.isOpen()) {
            Event event;
            textsetup(t1, font, "HP " + to_string(p->gethp()), 50, 30);
            textsetup(t2, font, "HP " + to_string(e->gethp()), 700, 30);
            textsetup(t3, font, "Stun " + to_string(p->getstun()), 50, 60);
            textsetup(t4, font, "Stun " + to_string(e->getstun()), 700, 60);

            distance = petmove.restart().asSeconds();
            
            while (window.pollEvent(event)) {
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num0)
                    return false;
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::G) {
                    if (potion == true) {
                        potiontimer.restart();
                        potion = false;
                        user->setheal(user->getheal() + 1);
                    }
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::T) {
                    if (user->getmana() >= 1 && itemused == false) {
                        user->setmana(user->getmana() - 1);
                        useability = true;
                    }
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Y) {
                    if (user->getbuff() >= 1 && itemused==false) {
                        user->setbuff(user->getbuff() - 1);
                        p->setspeed(p->getspeed() * 2);
                        itemused = true;
                        itemtype = 2;
                        itemtimer.restart();
                    }
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::U) {
                    if (user->getshield() >= 1 && itemused == false) {
                        user->setshield(user->getshield() - 1);
                        p->setdef(p->getdef() * 2);
                        itemused = true;
                        itemtype = 3;
                        itemtimer.restart();

                    }
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::I) {
                    if (user->getheal() >= 1 && itemused == false) {
                        user->setheal(user->getheal() - 1);
                        p->sethp(p->gethp() + 20);
                        
                        
                    }
                }

                if (event.type == Event::KeyPressed && event.key.code == Keyboard::P) {
                    if (attack == false && p->getstun() == 0) {
                        attack = true;
                        Vector2f pos1 = p->getpos();
                        Vector2f pos2 = e->getpos();
                        ball.setPosition(pos1);
                        fire.play();

                        if (pos1.x < pos2.x)
                            balldir = 1;
                        else balldir = -1;
                    }
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::K) {
                    if (useability == true) {
                        abilitytimer.restart();
                        if (p->getid() == 1) {
                            p->attack1(e);
                            useability = false;
                        }
                        if (p->getid() == 2 || p->getid() == 3) {
                            p->attack1(e);
                            useability = false;
                            timedability1 = true;
                        }
                        if (p->getid() == 4) {
                            p->attack1(e);
                            useability = false;
                        }

                    }
                }

                if (event.type == Event::KeyPressed && event.key.code == Keyboard::L) {
                    if (useability == true) {
                        abilitytimer.restart();

                        if ((p->getid() == 1 || p->getid() == 4)) {
                            p->attack2(e);
                            useability = false;
                            timedability2 = true;
                        }
                        if (p->getid() == 2) {
                            p->attack2(e);
                            useability = false;
                        }
                        if (p->getid() == 3) {
                            p->attack2(e);
                            useability = false;
                            timedability2 = true;
                        }
                    }
                }
                aimove = rand() % 3;
           
                if (aiattack.getElapsedTime().asSeconds() > 1) {
                    aiattack.restart();
                    if (aimove == 0) {
                        if (eattack == false && e->getstun() == 0) {
                            eattack = true;
                            Vector2f pos1 = p->getpos();
                            Vector2f pos2 = e->getpos();
                            eball.setPosition(pos2);
                            fire.play();

                            if (pos2.x < pos1.x)
                                eballdir = 1;
                            else eballdir = -1;
                        }
                    }
                    if (aimove == 1) {
                        if (euseability == true) {
                            eabilitytimer.restart();
                            if (e->getid() == 1) {
                                e->attack1(p);
                                euseability = false;
                            }
                            if (e->getid() == 2 || e->getid() == 3) {
                                e->attack1(p);
                                euseability = false;
                                etimedability1 = true;
                            }
                            if (e->getid() == 4 && path < 100) {
                                e->attack1(p);
                                euseability = false;
                            }

                        }
                        else {
                            if (eattack == false && e->getstun() == 0) {
                                eattack = true;
                                Vector2f pos1 = p->getpos();
                                Vector2f pos2 = e->getpos();
                                eball.setPosition(pos2);
                                fire.play();

                                if (pos2.x < pos1.x)
                                    eballdir = 1;
                                else eballdir = -1;
                            }
                        }

                    }
                    if (aimove == 2) {
                        if (euseability == true) {
                            eabilitytimer.restart();

                            if ((e->getid() == 1 || e->getid() == 4)) {
                                e->attack2(p);
                                euseability = false;
                                etimedability2 = true;
                            }
                            if (e->getid() == 2) {
                                e->attack2(p);
                                euseability = false;
                            }
                            if (e->getid() == 3) {
                                e->attack2(p);
                                euseability = false;
                                etimedability2 = true;
                            }
                        }
                        else {
                            if (eattack == false && e->getstun() == 0) {
                                eattack = true;
                                Vector2f pos1 = p->getpos();
                                Vector2f pos2 = e->getpos();
                                eball.setPosition(pos2);
                                fire.play();

                                if (pos2.x < pos1.x)
                                    eballdir = 1;
                                else eballdir = -1;
                            }
                        }
                    }
                }
            }
            if ( e->gethp() <= 0) return true;
            if (p->gethp() <= 0) return false;
            if (battletimer.getElapsedTime().asSeconds() > 60) return false;
            
            if (itemused == true) {
                if (itemtimer.getElapsedTime().asSeconds() > 5) {
                    if (itemtype == 2) {
                        p->setspeed(p->getspeed() / 2);
                        itemused = false;
                    }
                    if (itemtype == 3) {
                        p->setdef(p->getdef() / 2);
                        itemused = false;
                    }
                }
            }

            if (useability == false) {
                if (abilitytimer.getElapsedTime().asSeconds() >= 5)
                    useability = true;
            }
            if (euseability == false) {
                if (eabilitytimer.getElapsedTime().asSeconds() >= 5)
                    euseability = true;
            }
            if (timedability1 == true) {
                if (p->getid() == 2) {
                    if (p->gettime() >= 2.5) {
                        p->sethp(p->gethp() + 10);
                        timedability1 = false;
                    }
                }
                if (p->getid() == 3) {
                    if (p->gettime() >= 5) {
                        timedability1 = false;
                        p->setdef(p->getdef() / 2);
                    }

                }

            }
            if (etimedability1 == true) {
                if (e->getid() == 2) {
                    if (e->gettime() >= 2.5) {
                        e->sethp(e->gethp() + 10);
                        etimedability1 = false;
                    }
                }
                if (e->getid() == 3) {
                    if (e->gettime() >= 5) {
                        etimedability1 = false;
                        e->setdef(e->getdef() / 2);
                    }

                }

            }
            if (timedability2 == true) {

                if (p->getid() == 1 || p->getid() == 4) {
                    if (p->gettime() >= 5) {
                        timedability2 = false;
                        e->setstun(0);
                    }
                }
                if (p->getid() == 3) {
                    if (p->gettime() >= 5) {
                        timedability2 = false;
                        p->setspeed(p->getspeed() / 2);
                    }
                }
            }
            if (etimedability2 == true) {

                if (e->getid() == 1 || e->getid() == 4) {
                    if (e->gettime() >= 5) {
                        etimedability2 = false;
                        p->setstun(0);
                    }
                }
                if (e->getid() == 3) {
                    if (e->gettime() >= 5) {
                        etimedability2 = false;
                        e->setspeed(e->getspeed() / 2);
                    }
                }
            }
           Vector2f opp = p->getpos();
            Vector2f npp;
            if (Keyboard::isKeyPressed(Keyboard::W)) {
                p->movepet(0, -(p->getspeed() * distance));
            }

            else if (Keyboard::isKeyPressed(Keyboard::S)) {
                p->movepet(0, (p->getspeed() * distance));
            }
            else if (Keyboard::isKeyPressed(Keyboard::A)) {
                p->movepet(-(p->getspeed() * distance), 0);
            }
            else if (Keyboard::isKeyPressed(Keyboard::D)) {
                p->movepet((p->getspeed() * distance), 0);
            }
            npp = p->getpos();

            
           
            Vector2f oep = e->getpos();
            Vector2f nep;
            float path;
            path = sqrt(pow((npp.x - oep.x), 2) + pow((npp.y - oep.y), 2));
            if (path >= 400) {
                if (npp.x < oep.x)
                    e->movepet(-(e->getspeed() * distance), 0);
                if (npp.x >= oep.x)
                    e->movepet((e->getspeed() * distance), 0);
                if (npp.y > oep.y)
                    e->movepet(0, (e->getspeed() * distance));
                if (npp.y <= oep.y)
                    e->movepet(0, -(e->getspeed() * distance));
            }
            else if (path <= 200) {
                if (npp.x < oep.x)
                    e->movepet((e->getspeed() * distance), 0);
                else if(npp.x >= oep.x)
                    e->movepet(-(e->getspeed() * distance), 0);
            }
            else {
                if (npp.y > oep.y)
                    e->movepet(0, (e->getspeed() * distance));
                if (npp.y <= oep.y)
                    e->movepet(0, -(e->getspeed() * distance));
            }
            


        

             nep = e->getpos();
            window.clear();
            window.draw(arena);
            window.draw(wall);
            window.draw(wall2);
            window.draw(wall3);
            window.draw(wall4);
            if (p->checkcollision(wall) && p->checkcollision(wall2) && p->checkcollision(wall3) && p->checkcollision(wall4) ) {
                p->printpet(window);
                opp = npp;
            }
            else {
                p->setpos(opp.x,opp.y);
                //p->sethp(p->gethp() - 1);
                npp = p->getpos();
                p->printpet(window);
            }
            if (e->checkcollision(wall) && e->checkcollision(wall2) && e->checkcollision(wall3) && e->checkcollision(wall4)) {
                e->printpet(window);
                oep = nep;
            }
            else {
                e->setpos(oep.x, oep.y);
                //e->sethp(e->gethp() - 1);
                e->printpet(window);
                nep = p->getpos();
            }
            if (attack == true) {
                window.draw(ball);

                ball.move(distance * 400 *balldir,0);
                

                Vector2f ballpos = ball.getPosition();
                if (!e->checkcollision(ball)) {
                    p->attack(e);
                attack = false;
                }
                if (ballpos.x > 800 || ballpos.x < 0) 
                    attack = false;
                
                if (checktwocollision(ball, wall) || checktwocollision(ball, wall2) || checktwocollision(ball, wall3) || checktwocollision(ball, wall4))
                attack = false;
            
                
            }
            if (eattack == true) {
                window.draw(eball);

                eball.move(distance * 400 * eballdir, 0);


                Vector2f eballpos = eball.getPosition();
                if (!p->checkcollision(eball)) {
                    e->attack(p);
                    eattack = false;
                }
                if (eballpos.x > 800 || eballpos.x < 0)
                    eattack = false;

                if (checktwocollision(eball, wall) || checktwocollision(eball, wall2) || checktwocollision(eball, wall3) || checktwocollision(eball, wall4))
                    eattack = false;

                
            }
            

            if (potiontimer.getElapsedTime().asSeconds() >= 10) {
                if (potion == false) {
                    pup.setScale(0.1, 0.1);
                    int x = rand() % 800;
                    int y = rand() % 600;
                    pup.setPosition(x, y);
                    window.draw(pup);
                    potion = true;
                }
                else window.draw(pup);
                
            }
            textsetup(t5, font, "Time : " + to_string(battletimer.getElapsedTime().asSeconds()), 300, 50);
            window.draw(t1);
            window.draw(t2);
            window.draw(t3);
            window.draw(t4);
            window.display();
        }
    }
    };




class training {
public:
    //seleccting a pet for training
    void trainingcamp(RenderWindow&window,Font&font,player*p,int type) {
        Texture hp;
        hp.loadFromFile("menu.png");
        Sprite home(hp);
        Vector2u s1 = hp.getSize();
        Vector2u s2 = window.getSize();
        float a = (float)s2.x / s1.x;
        float b = (float)s2.y / s1.y;
        home.setScale(a, b);
        pet**pets = p->givepets();
        pets[0]->setpos(100, 300);
        pets[1]->setpos(300, 300);
        pets[2]->setpos(500, 300);
        pets[3]->setpos(700, 300);
        bool flag=false;
        bool flag2 = false;
        Text t1,t2;
        textsetup(t1, font, "training successful 100 points earned", 200, 100);
        textsetup(t2, font, "LEVEL UP", 200, 150);

        window.clear();
        while (window.isOpen()) {
            Event event;
            while (window.pollEvent(event)) {
                if (event.type==Event::KeyPressed && event.key.code == Keyboard::Num0)
                    return;
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::A) {
                    if (type == 1) {
                        flag = trainpet(window, font, pets[0]);
                        pets[0]->setpos(100, 300);
                    }
                    else if (type == 2) {
                        flag2=increasestats(p, pets[0]);
                    }
                   
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::B) {
                    if (type == 1) {
                        flag = trainpet(window, font, pets[1]);
                        pets[1]->setpos(300, 300);
                    }
                    else if (type == 2) {
                        flag2=increasestats(p, pets[1]);
                    }

                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::C) {
                    if (type == 1) {
                        flag = trainpet(window, font, pets[2]);
                        pets[2]->setpos(500, 300);
                    }
                    else if (type == 2) {
                       flag2 =increasestats(p, pets[2]);
                    }
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::D) {
                    if (type == 1) {
                        flag = trainpet(window, font, pets[3]);
                        pets[3]->setpos(700, 300);
                    }
                    else if (type == 2) {
                       flag2= increasestats(p, pets[3]);
                    }
                }
            }
            window.clear();
            if (flag ==true) {
                window.draw(t1);
                p->setpts(p->getpts() + 100);
                return;
            }
            if (flag2 == true) {
                window.draw(t2);
            }
            window.draw(home);
            pets[0]->printpet(window);
            pets[1]->printpet(window);
            pets[2]->printpet(window);
            pets[3]->printpet(window);
            window.display();

        }
    }
    // for playing the training ground
    bool trainpet(RenderWindow& window, Font& font,pet*p) {
        Texture bg,obs;
        Clock clock;
        Clock timer;
        float time=0;
        float distance,obsdistance;
        Clock obstimer;
        float obsspeed = 100;
        bg.loadFromFile("trining.png");
        obs.loadFromFile("obstacle.png");
        Sprite wall(obs),wall2(obs),wall3(obs),wall4(obs);
        obstaclesetup(wall, 0, 100, 0.2, 0.2);
        obstaclesetup(wall2, 800, 200, 0.2, 0.2);
        obstaclesetup(wall3, 0, 300, 0.2, 0.2);
        obstaclesetup(wall4, 800, 450, 0.2, 0.2);
        Sprite ground(bg);
        Vector2u s1 = bg.getSize();
        Vector2u s2 = window.getSize();
        float a = (float)s2.x / s1.x;
        float b = (float)s2.y / s1.y;
        ground.setScale(a, b);
        while (window.isOpen()) {
            distance=clock.restart().asSeconds();
            obsdistance = obstimer.restart().asSeconds();
            Event event;
           
            while (window.pollEvent(event)) {
                if (time >= 30)
                    return true; 
            }
            if (Keyboard::isKeyPressed(Keyboard::W))
                p->movepet(0, -(p->getspeed() * distance));

            if (Keyboard::isKeyPressed(Keyboard::S))
                p->movepet(0, (p->getspeed() * distance));


            if (Keyboard::isKeyPressed(Keyboard::A))
                p->movepet(-(p->getspeed() * distance), 0);


            if (Keyboard::isKeyPressed(Keyboard::D))
                p->movepet((p->getspeed() * distance),0);
            wall.move(obsspeed * obsdistance, 0);
            wall2.move(-obsspeed * obsdistance, 0);
            wall3.move(obsspeed * obsdistance, 0);
            wall4.move(-obsspeed * obsdistance, 0);
            
            newobs(wall);
            newobs(wall2);
            newobs(wall3);
            newobs(wall4);
     
            window.clear();
            window.draw(ground);
            window.draw(wall);
            window.draw(wall2);
            window.draw(wall3);
            window.draw(wall4);
            Vector2f petpos=p->getpos();
            if (p->checkcollision(wall) && p->checkcollision(wall2) && p->checkcollision(wall3) && p->checkcollision(wall4) && petpos.x<=1000 && petpos.x>=0 && petpos.y>=0 && petpos.x<=700){
                p->printpet(window);
            }
            else {
                return false;
            }
            time=timer.getElapsedTime().asSeconds();
            window.display();

        }
    }
    // to upgrade the player
    bool increasestats(player*p,pet*p1) {
       
        if (p->getpts() >= 1000) {
            p1->increaselevel();
            p->setpts(p->getpts() - 1000);
            return true;
        }
        else return false;
    }
};
class shop {
    item* items;
public:
    shop() {
        items = new item[4];
        for (int i = 0;i < 4;i++) {
            items[i].settype(i + 1);
            if (i == 0) {
                items[i].setname("MANA POTION");
            }
            if (i == 1) {
                items[i].setname("HEALING POTION");
            }
            if (i == 2) {
                items[i].setname("BUFF POTION");
            }
            if (i == 3) {
                items[i].setname("SHIELD POTION");
            }
        }
    }
    // purchasing the items and displaying the shop
    void purchase(RenderWindow& window, Font& font, player* p) {
        if (p == NULL) return;
        Texture hp;
        hp.loadFromFile("shop.png");
        Sprite home(hp);
        Vector2u s1 = hp.getSize();
        Vector2u s2 = window.getSize();
        float a = (float)s2.x / s1.x;
        float b = (float)s2.y / s1.y;
        home.setScale(a, b);
        Text t1, t2, t3, t4, t5;
        bool f1 = false;
        textsetup(t1, font, "A. MANA POTION", 100, 130);
        textsetup(t2, font, "B. HEALING POTION", 100, 160);
        textsetup(t3, font, "C. BUFF POTION", 100, 190);
        textsetup(t4, font, "D. SHIELD POTION", 100, 220);
        textsetup(t5, font, "cannot purchase item", 100, 50);
        t1.setFillColor(Color::White);
        t2.setFillColor(Color::White);
        t3.setFillColor(Color::White);
        t4.setFillColor(Color::White);
        t5.setFillColor(Color::White);
        while (window.isOpen()) {
            Event event;
            while (window.pollEvent(event)) {
                if (Event::KeyPressed && event.key.code == Keyboard::Num0)
                    return;
                if (Event::KeyPressed && event.key.code == Keyboard::A) {
                    if (p->getcoins() >= 100) {
                        p->setmana(p->getmana() + 1);
                        p->setcoins(p->getcoins() - 100);
                    }
                    else f1 = true;
                }
                if (Event::KeyPressed && event.key.code == Keyboard::B) {
                    if (p->getcoins() >= 100) {
                        p->setcoins(p->getcoins() - 100);
                        p->setheal(p->getheal() + 1);
                    }
                    else f1 = true;
                }
                if (Event::KeyPressed && event.key.code == Keyboard::C) {
                    if (p->getcoins() >= 100 ) {
                        p->setcoins(p->getcoins() - 100);
                        p->setbuff(p->getbuff() + 1);
                    }
                    else f1 = true;
                }
                if (Event::KeyPressed && event.key.code == Keyboard::D) {
                    if (p->getcoins() >= 100) {
                        p->setcoins(p->getcoins() - 100);
                        p->setshield(p->getshield() + 1);

                    }
                    else f1 = true;
                }
            }
            
            window.clear();
            if (f1 == true) {
                window.draw(t5);
            }
            window.draw(home);
            window.draw(t1);
            window.draw(t2);
            window.draw(t3);
            window.draw(t4);
            window.display();
        }
    }
    ~shop() {
        delete[] items;
    }
};
// save and load data 
void savedata(player* p, Font& font) {
    Text t1;

    ofstream outfile("playerdata.txt");
    if (!outfile) {
        cout << "error in write data" << endl;
    }
    else {
        p->writeplayerdata(outfile);
    }
}
void loaddata(player* p, Font& font) {
    ifstream infile("playerdata.txt");
    if (!infile)
        cout << "error in read" << endl;
    else {
        p->readplayerdata(infile);
    }
}
// main game that has all components of game
class maingame {
     battlearena ba;
    player* p;
     shop s;
     training t; 
public:
    void createplayer() {
        p = new player;
    }
    ~maingame() {
        delete p;
    }
    // function menu to go to differernt pages
    void enter(RenderWindow&window, Font&font) {
        Texture hp;
        hp.loadFromFile("menu.png");
        Sprite home(hp);
        Vector2u s1 = hp.getSize();
        Vector2u s2 = window.getSize();
        float a = (float)s2.x / s1.x;
        float b = (float)s2.y / s1.y;
        home.setScale(a, b);
        Text t1, t2, t3, t4, t5,t6,t7;
        textsetup(t1, font, "0. return to main menu", 250, 200);
        textsetup(t2, font, "1.go to guild", 250, 230);
        textsetup(t3, font, "2. go to battlearena", 250, 260);
        textsetup(t4, font, "3. go to training", 250, 290);
        textsetup(t5, font, "4. shop", 250, 320);
        textsetup(t6, font, "5. Items", 250, 350);
        textsetup(t7, font, "6. Upgrade", 250, 380);
        
        while (window.isOpen()) {
            Event event;
            while(window.pollEvent(event)) {
                if (event.type == Event::Closed) window.close();
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num0)
                    return;
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num1) {
                    p->guildfunc(window,font);
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num2) {
                    ba.battlearenamenu(window, font,p);
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num3) {
                    t.trainingcamp(window, font, p,1);

                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num4) {
                    s.purchase(window, font, p);
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num5) {
                    p->displayitems(window,font);
                        
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num6) {
                    t.trainingcamp(window, font, p, 2);
                }
            }
            window.clear();
            window.draw(home);
            window.draw(t1);
            window.draw(t2);
            window.draw(t3);
            window.draw(t4);
            window.draw(t5);
            window.draw(t6);
            window.draw(t7);
            window.display();
        }
    }
    // mainmenu
    void mainmenu() {
        
        bgmusic.openFromFile("bgmusic.ogg");
        fire.openFromFile("attack.ogg");
        bgmusic.setLoop(true);
        bgmusic.play();
        Texture hp;
        hp.loadFromFile("home.png");
        Sprite home(hp);
       
        Font font;
        if (!font.loadFromFile("font.ttf"))
            cout << "font is not loaded";
        Text t1, t2, t3,t4;
        t1.setString("0. exit\n");
        t2.setString("1. create new game\n");
        t3.setString("2. load old game\n");
        t4.setString("3. save game\n");
        t1.setFont(font);
        t2.setFont(font);
        t3.setFont(font);
        t4.setFont(font);
        t1.setPosition(300, 350);
        t2.setPosition(300, 390);
        t3.setPosition(300, 430);
        t4.setPosition(300, 470);
        t1.setFillColor(Color::Black);
        t2.setFillColor(Color::Black);
        t3.setFillColor(Color::Black);
        t4.setFillColor(Color::Black);
        RenderWindow window(VideoMode(800, 600), "mainmenu");
        Vector2u s1 = hp.getSize();
        Vector2u s2 = window.getSize();
        float a = (float)s2.x / s1.x;
        float b = (float)s2.y / s1.y;
        home.setScale(a, b);
        while (window.isOpen()) {
            Event event;
            while (window.pollEvent(event)) {
                if (event.type == Event::Closed) window.close();
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num0) {
                    savedata(p, font);
                    return;
                }
                else if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num1) {
                    createplayer();
                    p->setname(window, font);
                    enter(window,font);
                }
                else if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num2) {
                    createplayer();
                    loaddata(p, font);
                    enter(window, font);
                }
                else if (event.type == Event::KeyPressed && event.key.code == Keyboard::Num3) {
                    savedata(p, font);
                }
            }
            
            window.clear();
            window.draw(home);
            window.draw(t1);
            window.draw(t2);
            window.draw(t3);
            window.draw(t4);
            window.display();
        }
    }

};

int main()
{
    maingame game;
    game.mainmenu();
	



}
