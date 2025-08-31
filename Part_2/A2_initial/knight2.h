#ifndef __KNIGHT2_H__
#define __KNIGHT2_H__

#include "main.h"

// #define DEBUG
class BaseItem;
class BaseKnight;
class Events;

//checkPythagoras
bool checkPythagoras(int mhp);

//checkPrime
bool checkPrime(int mhp);

struct nodeBage{
    BaseItem *data;
    nodeBage *next;
};

enum ItemType {ANTIDOTE, PHONEIXDOWNI, PHONEIXDOWNII, PHONEIXDOWNIII, PHONEIXDOWNIV};

class BaseBag {
protected:
    BaseKnight *knight;
    int count;
    int capacity;
    nodeBage *head;
public:
    BaseBag(BaseKnight *knight,int pd1,int atd){
        this->knight=knight;
        this->count=0;
    };
    virtual bool insertFirst(BaseItem *item);
    virtual BaseItem *get(ItemType itemType);
    virtual BaseItem *checkFirstCanUseItem(BaseKnight *knight); 
    virtual void removeitem(nodeBage *h,ItemType itemType);
    virtual void removefirst3item();
    virtual string toString() const;
    void setCount(int count){
        this->count=count;
    };
    int getCount(){
        return count;
    };
    void setHead(nodeBage *head){
        this->head=head;
    };
    nodeBage *getHead(){
        return head;
    };
};

enum OpponentType { MADBEAR, BANDIT, LORDLUPIN, ELF, TROLL, TORNBERY, QUEENOFCARDS, NINADERINGS, DURIANGARDEN, OMEGAWEAPON, HADES };
class BaseOpponent{
protected:
    OpponentType opponentType;
    int baseDamage;
    int levelO;
    int i;
    int eventid;
    int addGil;
public:
    BaseOpponent(int i,int eventid){
       levelO=(i + eventid)%10 + 1;
    }
    int getBaseDamage(){
        return baseDamage;
    }
    int getLevelO(){
        return levelO;
    }
    OpponentType getOpponentType(){
        return opponentType;
    }
    int getAddGil(){
        return addGil;
    }
};

enum KnightType { PALADIN = 0, LANCELOT, DRAGON, NORMAL };
class BaseKnight {
protected:
    int id;
    int hp;
    int maxhp;
    int level;
    int gil;
    int antidote;
    int phoenixdownI;
    BaseBag * bag;
    KnightType knightType;
    bool bepoisioned;
    int knightBaseDamge;
public:
    BaseKnight(int id, int maxhp, int level, int gil, int antidote, int phoenixdownI){
        this->id=id;
        this->hp=maxhp;
        this->maxhp=maxhp;
        this->level=level;
        this->gil=gil;
        this->antidote=antidote;
        this->phoenixdownI=phoenixdownI;
        this->bepoisioned=false;
    }
    void setHp(int hp){
        this->hp=hp;
    }
    int getHp(){
        return hp;
    }
    int getMaxhp(){
        return maxhp;
    }
    void setLevel(int level){
        this->level=level;
    }
    int getLevel(){
        return level;
    }
    void setGil(int gil){
        this->gil=gil;
    }
    int getGil(){
        return gil;
    }
    int getAntidote(){
        return antidote;
    }
    int getPhoenixdownI(){
        return phoenixdownI;
    }
    void setBepoisioned(bool bepoisioned){
        this->bepoisioned=bepoisioned;
    }
    bool getBepoisioned(){
        return bepoisioned;
    }
    KnightType getKnightType(){
        return knightType;
    }
    void setBag(BaseBag *bag){
        this->bag=bag;
    } 
    BaseBag *getBag(){
        return bag;
    } 
    int getKnightBaseDamage(){
        return knightBaseDamge;
    }
    static BaseKnight * create(int id, int maxhp, int level, int gil, int antidote, int phoenixdownI);
    string toString() const;
};

class ArmyKnights {
private:
    int initialknum;
    int knights_num;
    BaseKnight **army;
    int last_knightindex;
    bool PaladinShield,LancelotSpear,GuinevereHair,ExcaliburSword,omegaMeet,hadesMeet;
public:
    ArmyKnights (const string & file_armyknights);
    ~ArmyKnights();
    bool casehplore0();
    bool fight(BaseOpponent * opponent);
    bool adventure (Events * events);
    int count() const;
    BaseKnight * lastKnight() const;

    bool hasPaladinShield() const;
    bool hasLancelotSpear() const;
    bool hasGuinevereHair() const;
    bool hasExcaliburSword() const;
    bool OmegaMeet() const;
    bool HadesMeet() const;

    void printInfo() const;
    void printResult(bool win) const;
};

class BaseItem {
protected:
    ItemType itemType;
public:
    ItemType getItemType(){
        return itemType;
    };
    virtual bool canUse ( BaseKnight * knight ) = 0;
    virtual void use ( BaseKnight * knight ) = 0;
};

class Antidote:public BaseItem{
public:
    Antidote(){
        this->itemType=ANTIDOTE;
    }
    bool canUse ( BaseKnight * knight ){
        if(knight->getBepoisioned()==true){return true;}
        else {return false;}
    }
    void use ( BaseKnight * knight ){
        knight->setBepoisioned(false);
    }
};

class PhoenixDownI:public BaseItem{
public:
    PhoenixDownI(){
        this->itemType=PHONEIXDOWNI;
    }
    bool canUse ( BaseKnight * knight ){
        if(knight->getHp()<=0){return true;}
        else{return false;}
    }
    void use ( BaseKnight * knight ){
        knight->setHp(knight->getMaxhp());
    }
};

class PhoenixDownII:public BaseItem{
public:
    PhoenixDownII(){
        this->itemType=PHONEIXDOWNII;
    }
    bool canUse ( BaseKnight * knight ){
        int a=knight->getHp();
        int b=(knight->getMaxhp())/4;
        if(a<b){return true;}
        else {return false;}
    }
    void use ( BaseKnight * knight ){
        knight->setHp(knight->getMaxhp());
    }
};

class PhoenixDownIII:public BaseItem{
public:
    PhoenixDownIII(){
        this->itemType=PHONEIXDOWNIII;
    }
    bool canUse ( BaseKnight * knight ){
        int a=knight->getHp();
        int b=(knight->getMaxhp())/3;
        if(a<b){return true;}
        else{return false;}
    }
    void use ( BaseKnight * knight ){
        int a=knight->getHp();
        int b=(knight->getMaxhp())/3;
        int c=(knight->getMaxhp())/4;
        if(a<=0){knight->setHp(b);}
        else{knight->setHp(a+c);}
    }
};

class PhoenixDownIV:public BaseItem{
public:
    PhoenixDownIV(){
        this->itemType=PHONEIXDOWNIV;
    }
    bool canUse ( BaseKnight * knight ){
        int a=knight->getHp();
        int b=(knight->getMaxhp())/2;
        if(a<b){return true;}
        else{return false;}
    }
    void use ( BaseKnight * knight ){
        int a=knight->getHp();
        int b=(knight->getMaxhp())/2;
        int c=(knight->getMaxhp())/5;
        if(a<=0){knight->setHp(b);}
        else{knight->setHp(a+c);}
    }
};

class Events {
private:
    int events_num;
    int *events_ar;
public:
    Events(const string&file_events);
    ~Events();
    int count() const;
    int get(int i) const;
};

class KnightAdventure {
private:
    ArmyKnights * armyKnights;
    Events * events;

public:
    KnightAdventure();
    ~KnightAdventure(){
        delete armyKnights;
        delete events;
    }; // TODO:

    void loadArmyKnights(const string &file_armyknights);
    void loadEvents(const string &file_events);
    void run();
};

#endif // __KNIGHT2_H__