#include "knight2.h"

//checkPythagoras
bool checkPythagoras(int mhp){
    int a,b,c;
    stringstream ssin;
    string s,s1,s2,s3;
    s=to_string(mhp);
    if(s.length()<3){return false;};
    s1=s[0];
    s2=s[1];
    s3=s[2];
    ssin.str(s1);
    ssin>>a;
    ssin.clear();
    ssin.str(s2);
    ssin>>b;
    ssin.clear();
    ssin.str(s3);
    ssin>>c;
    int ar[3];
    ar[0]=a;ar[1]=b;ar[2]=c;
    for(int i=0;i<3;i++){
        if(ar[i]==0){return false;}
    }
    int max,m,min;
    max=a;
    for(int i=0;i<3;i++){
        if(max<ar[i]){max=ar[i];}
    }
    min=a;
    for(int i=0;i<3;i++){
        if(ar[i]<min){min=ar[i];}
    }
    for(int i=0;i<3;i++){
        if((ar[i]!=min)&&(ar[i]!=max)){m=ar[i];}
    }
    if(min*min+m*m==max*max){return true;}
    else{return false;}
}

//checkPrime
bool checkPrime(int mhp){
    if(mhp<=1){return false;};
    for(int i=2;i<mhp;i++){
        if(mhp%i==0){return false;}
    }
    return true;
};

/* * * BEGIN implementation of class BaseBag * * */
nodeBage *createNode(BaseItem *item){
    nodeBage *temp = new nodeBage;
    temp->next = NULL;
    temp->data = item; 
    return temp;
}

nodeBage *addHead(nodeBage *head, BaseItem *item){
	nodeBage *temp = createNode(item);
	temp->next = head;
	head = temp;
	return head;
}

void removeHead(nodeBage *head){
    nodeBage *temp=head;
    head=head->next;
    delete temp;
}

bool BaseBag::insertFirst(BaseItem * item){
    if(count==0){
        head=createNode(item);
        count++;
        return true;
    }
    else if(capacity==-1||count<capacity){
        head=addHead(head,item);
        count++;
        return true;
    }
    else {return false;}
}

BaseItem *BaseBag::get(ItemType itemType){
    BaseItem *a=NULL;
    for(nodeBage *c=head; c!=NULL; c=c->next){
        if(c!=NULL && (c->data->getItemType()==itemType)){
            a=c->data;
            break;
        };
    }
    return a;
}

BaseItem *BaseBag::checkFirstCanUseItem(BaseKnight *knight){
    BaseItem *a=NULL;
    for(nodeBage *c=head; c!=NULL; c=c->next){
        if(c!=NULL){
            if(c->data->canUse(knight)){
                a=c->data;
                break;
            };
        }
    }
    return a;
}

void BaseBag::removeitem(nodeBage *h,ItemType itemType){
    nodeBage *b=h;
    int x=count;
    for(nodeBage *c=h; c!=NULL; c=c->next){
        if((c !=NULL) && (c->data->getItemType()==itemType)){
            if(h==c){
                h=c->next;
            }
            else if(h->next==c){
                h->next=c->next;
            }
            else{
                nodeBage *a=h;
                h=h->next;
                b->next=a;
                a->next=c->next;
            }
            head=h;
            count--;
            break;
        }
        b=c;
    }
    if(count==x-1){}
    else{head=h;}
}

void BaseBag::removefirst3item(){
    for(int i=0;i<3;i++){
        removeHead(head);
        count--;
    }
}
string BaseBag::toString() const{
    string bageinfo;
    string c;
    c=to_string(count);
    bageinfo="Bag[count="+c+";";
    nodeBage *_head=head;
    if (count==0){bageinfo+="]";return bageinfo;}
    else{
    for(int i=0;i<count;i++){
        if(i==count-1){
           if(_head->data->getItemType()==0){bageinfo+="Antidote]";}
           else if(_head->data->getItemType()==1){bageinfo+="PhoenixI]";}
           else if(_head->data->getItemType()==2){bageinfo+="PhoenixII]";}
           else if(_head->data->getItemType()==3){bageinfo+="PhoenixIII]";}
           else {bageinfo+="PhoenixIV]";} 
        }
        else{
        if(_head->data->getItemType()==0){bageinfo+="Antidote,";}
        else if(_head->data->getItemType()==1){bageinfo+="PhoenixI,";}
        else if(_head->data->getItemType()==2){bageinfo+="PhoenixII,";}
        else if(_head->data->getItemType()==3){bageinfo+="PhoenixIII,";}
        else {bageinfo+="PhoenixIV,";}
        }
        _head=_head->next;
    }
    return bageinfo;
    }
}

class DragonBage:public BaseBag{
public:
    DragonBage(BaseKnight *knight,int pd1,int atd):BaseBag(knight,pd1,atd){
        this->head=NULL;
        this->capacity=14;
        for(int i=0;i<pd1;i++){
            insertFirst(new PhoenixDownI());
        }
    }
};

class LancelotBage:public BaseBag{
public:
    LancelotBage(BaseKnight *knight,int pd1,int atd):BaseBag(knight,pd1,atd){
        this->head=NULL;
        this->capacity=16;
        for(int i=0;i<pd1;i++){
            insertFirst(new PhoenixDownI());
        }
        for(int i=0;i<atd;i++){
            insertFirst(new Antidote());
        }
    }
};

class NormalBage:public BaseBag{
public:
    NormalBage(BaseKnight *knight,int pd1,int atd):BaseBag(knight,pd1,atd){
        this->head=NULL;
        this->capacity=19;
        for(int i=0;i<pd1;i++){
            insertFirst(new PhoenixDownI());
        }
        for(int i=0;i<atd;i++){
            insertFirst(new Antidote());
        }
    }
};

class PaladinBage:public BaseBag{
public:
    PaladinBage(BaseKnight *knight,int pd1,int atd):BaseBag(knight,pd1,atd){
        this->head=NULL;
        this->capacity=-1;
         for(int i=0;i<pd1;i++){
            insertFirst(new PhoenixDownI());
        }
        for(int i=0;i<atd;i++){
            insertFirst(new Antidote());
        }
    }
};

/* * * END implementation of class BaseBag * * */
/* * * BEGIN implementation of class BaseOpponent * * */
class MadBearOpponent:public BaseOpponent{
public:
    MadBearOpponent(int i,int eventid):BaseOpponent(i,eventid){
        this->baseDamage=10;
        this->opponentType=MADBEAR;
        this->addGil=100;
    }
};

class BanditOpponent:public BaseOpponent{
public:
    BanditOpponent(int i,int eventid):BaseOpponent(i,eventid){
        this->baseDamage=15;
        this->opponentType=BANDIT;
        this->addGil=150;
    }
};

class LordLupinOpponent:public BaseOpponent{
public:
    LordLupinOpponent(int i,int eventid):BaseOpponent(i,eventid){
        this->baseDamage=45;
        this->opponentType=LORDLUPIN;
        this->addGil=450;
    }
};

class ElfOpponent:public BaseOpponent{
public:
    ElfOpponent(int i,int eventid):BaseOpponent(i,eventid){
        this->baseDamage=75;
        this->opponentType=ELF;
        this->addGil=750;
    }
};

class TrollOpponent:public BaseOpponent{
public:
    TrollOpponent(int i,int eventid):BaseOpponent(i,eventid){
        this->baseDamage=95;
        this->opponentType=TROLL;
        this->addGil=800;
    }
};

class TornberyOpponent:public BaseOpponent{
public:
    TornberyOpponent(int i,int eventid):BaseOpponent(i,eventid){
        this->opponentType=TORNBERY;
    }
};

class QueenOfCardsOpponent:public BaseOpponent{
public:
    QueenOfCardsOpponent(int i,int eventid):BaseOpponent(i,eventid){
        this->opponentType=QUEENOFCARDS;
    }
};

class NinaDeRingsOpponent:public BaseOpponent{
public:
    NinaDeRingsOpponent(int i,int eventid):BaseOpponent(i,eventid){
        this->opponentType=NINADERINGS;
    }
};

class DurianGardenOpponent:public BaseOpponent{
public:
    DurianGardenOpponent(int i,int eventid):BaseOpponent(i,eventid){
        this->opponentType=DURIANGARDEN;
    }
};

class OmegaWeaponOpponent:public BaseOpponent{
public:
    OmegaWeaponOpponent(int i,int eventid):BaseOpponent(i,eventid){
        this->opponentType=OMEGAWEAPON;
    }
};

class HadesOpponent:public BaseOpponent{
public:
    HadesOpponent(int i,int eventid):BaseOpponent(i,eventid){
        this->opponentType=HADES;
    }
};
/* * * END implementation of class BaseOpponent * * */
/* * * BEGIN implementation of class BaseKnight * * */
class PaladinKnight:public BaseKnight{
public:
    PaladinKnight(int id, int maxhp, int level, int gil, int antidote, int phoenixdownI):BaseKnight(id, maxhp, level,gil, antidote, phoenixdownI){
        this->knightType=PALADIN;
        this->knightBaseDamge=0.06;
    }
};

class LancelotKnight:public BaseKnight{
public:
    LancelotKnight(int id, int maxhp, int level, int gil, int antidote, int phoenixdownI):BaseKnight(id, maxhp, level,gil, antidote, phoenixdownI){
        this->knightType=LANCELOT;
        this->knightBaseDamge=0.05;
    }
};

class DragonKnight:public BaseKnight{
public:
    DragonKnight(int id, int maxhp, int level, int gil, int antidote, int phoenixdownI):BaseKnight(id, maxhp, level,gil, antidote, phoenixdownI){
        this->knightType=DRAGON;
        this->knightBaseDamge=0.075;
    }
};

class NormalKnight:public BaseKnight{
public:
    NormalKnight(int id, int maxhp, int level, int gil, int antidote, int phoenixdownI):BaseKnight(id, maxhp, level,gil, antidote, phoenixdownI){
        this->knightType=NORMAL;
    }
};

BaseKnight * BaseKnight::create(int id, int maxhp, int level, int gil, int antidote, int phoenixdownI){
    if (checkPrime(maxhp)){return new PaladinKnight(id,maxhp,level,gil,antidote,phoenixdownI);}
    else if(checkPythagoras(maxhp)){return new DragonKnight(id,maxhp,level,gil,antidote,phoenixdownI);}
    else if(maxhp==888){return new LancelotKnight(id,maxhp,level,gil,antidote,phoenixdownI);} 
    else {return new NormalKnight(id,maxhp,level,gil,antidote,phoenixdownI);}
}


string BaseKnight::toString() const {
    string typeString[4] = {"PALADIN", "LANCELOT", "DRAGON", "NORMAL"};
    // inefficient version, students can change these code
    //      but the format output must be the same
    string s("");
    s += "[Knight:id:" + to_string(id) 
        + ",hp:" + to_string(hp) 
        + ",maxhp:" + to_string(maxhp)
        + ",level:" + to_string(level)
        + ",gil:" + to_string(gil)
        + "," + bag->toString()
        + ",knight_type:" + typeString[knightType]
        + "]";
    return s;
}

/* * * END implementation of class BaseKnight * * */

/* * * BEGIN implementation of class ArmyKnights * * */
ArmyKnights::ArmyKnights (const string & file_armyknights){
    ifstream inputfile_armyknights;
    inputfile_armyknights.open(file_armyknights);
    inputfile_armyknights>>knights_num;
    initialknum=knights_num;
    army= new BaseKnight*[knights_num];
    int HP,level,phoenixdownI,gil,antidote;
    for(int i=0;i<knights_num;i++){
        inputfile_armyknights>>HP>>level>>phoenixdownI>>gil>>antidote;
        army[i]=BaseKnight::create(i+1,HP,level,gil,antidote,phoenixdownI);
    }
    for(int i=0;i<knights_num;i++){
        if(army[i]->getKnightType()==0){army[i]->setBag(new PaladinBage(army[i],army[i]->getPhoenixdownI(),army[i]->getAntidote()));}
        else if(army[i]->getKnightType()==1){army[i]->setBag(new LancelotBage(army[i],army[i]->getPhoenixdownI(),army[i]->getAntidote()));}
        else if(army[i]->getKnightType()==2){army[i]->setBag(new DragonBage(army[i],army[i]->getPhoenixdownI(),army[i]->getAntidote()));}
        else {army[i]->setBag(new NormalBage(army[i],army[i]->getPhoenixdownI(),army[i]->getAntidote()));}
    }
    last_knightindex=knights_num-1;
    PaladinShield=0;
    LancelotSpear=0;
    GuinevereHair=0;
    ExcaliburSword=0;
    omegaMeet=0;
    hadesMeet=0;
    inputfile_armyknights.close();
}

ArmyKnights::~ArmyKnights(){
    delete[] army;
}

bool ArmyKnights::hasPaladinShield() const{
    if(PaladinShield){return true;}
    else {return false;}
};
bool ArmyKnights::hasLancelotSpear() const{
    if(LancelotSpear){return true;}
    else {return false;}
};
bool ArmyKnights::hasGuinevereHair() const{
    if(GuinevereHair){return true;}
    else {return false;}
};
bool ArmyKnights::hasExcaliburSword() const{
    if(ExcaliburSword){return true;}
    else {return false;}
};

bool ArmyKnights::OmegaMeet() const{
    if(omegaMeet){return true;}
    else {return false;}
};

bool ArmyKnights::HadesMeet() const{
    if(hadesMeet){return true;}
    else {return false;}
};

void ArmyKnights::printInfo() const {
    cout << "No. knights: " << this->count();
    if (this->count() > 0) {
        BaseKnight * lknight = lastKnight(); // last knight
        cout << ";" << lknight->toString();
    }
    cout << ";PaladinShield:" << this->hasPaladinShield()
        << ";LancelotSpear:" << this->hasLancelotSpear()
        << ";GuinevereHair:" << this->hasGuinevereHair()
        << ";ExcaliburSword:" << this->hasExcaliburSword()
        << endl
        << string(50, '-') << endl;
}

void ArmyKnights::printResult(bool win) const {
    cout << (win ? "WIN" : "LOSE") << endl;
}

int ArmyKnights::count() const{
    return knights_num;
}

BaseKnight *ArmyKnights::lastKnight() const{
    return army[last_knightindex];
}

bool ArmyKnights::casehplore0(){
    BaseItem *pd=army[last_knightindex]->getBag()->checkFirstCanUseItem(army[last_knightindex]);
                if(pd!=NULL){
                    pd->use(army[last_knightindex]);
                    army[last_knightindex]->getBag()->removeitem(army[last_knightindex]->getBag()->getHead(),pd->getItemType());
                    return true;
                }
                else{
                    if(army[last_knightindex]->getGil() >= 100){
                        army[last_knightindex]->setGil(army[last_knightindex]->getGil()-100);
                        int newhp=(1/2) * army[last_knightindex]->getMaxhp();
                        army[last_knightindex]->setHp(newhp);
                        return true;
                    }
                    else{
                        knights_num--;
                        last_knightindex--;
                        return false;
                    }
                }
}

bool ArmyKnights::fight(BaseOpponent * opponent){
    if((opponent->getOpponentType()>=0)&&(opponent->getOpponentType()<5)){
        if((army[last_knightindex]->getLevel() >= opponent->getLevelO())||(army[last_knightindex]->getKnightType()==LANCELOT)||(army[last_knightindex]->getKnightType()==PALADIN)){
            army[last_knightindex]->setGil(army[last_knightindex]->getGil()+opponent->getAddGil());
            int gildu=army[last_knightindex]->getGil()-999;
        if(gildu<=0){
            return true;
        }
        else{
        army[last_knightindex]->setGil(999);
        for(int i=last_knightindex-1;i>=0;i--){
            army[i]->setGil(army[i]->getGil()+gildu);
            gildu=army[i]->getGil()-999;
            if(gildu>0){
                army[i]->setGil(999);
            }
            else{
                break;
            }
        }
        return true;
        }
        }
        else{
            army[last_knightindex]->setHp(army[last_knightindex]->getHp() - opponent->getBaseDamage() * (opponent->getLevelO() - army[last_knightindex]->getLevel()));
            if(army[last_knightindex]->getHp() <= 0){
                return casehplore0();
            }
            else{
                BaseItem *pd=army[last_knightindex]->getBag()->checkFirstCanUseItem(army[last_knightindex]);
                if(pd!=NULL){
                    pd->use(army[last_knightindex]);
                    army[last_knightindex]->getBag()->removeitem(army[last_knightindex]->getBag()->getHead(),pd->getItemType());
                    return true;
                }
                else{
                    return true;
                }
            }
        }
    }
    else if(opponent->getOpponentType()==TORNBERY){
        if(army[last_knightindex]->getLevel() >= opponent->getLevelO()){
            army[last_knightindex]->setLevel(army[last_knightindex]->getLevel()+1);
            if(army[last_knightindex]->getLevel() > 10){army[last_knightindex]->setLevel(10);}
            return true;
        }
        else{
            if(army[last_knightindex]->getKnightType()==DRAGON){
                return true;
            }
            else{
            army[last_knightindex]->setBepoisioned(true);
            BaseItem *ant=army[last_knightindex]->getBag()->get(ANTIDOTE);
            if(ant!=NULL){
                ant->use(army[last_knightindex]);
                army[last_knightindex]->getBag()->removeitem(army[last_knightindex]->getBag()->getHead(),ANTIDOTE);
                return true;
            }
            else{
                if(army[last_knightindex]->getBag()->getCount() <= 3){
                    army[last_knightindex]->getBag()->setHead(NULL);
                    army[last_knightindex]->getBag()->setCount(0);
                    army[last_knightindex]->setHp(army[last_knightindex]->getHp()-10);
                    if(army[last_knightindex]->getHp() <= 0){
                        return casehplore0();
                    }
                    else {
                        BaseItem *pd=army[last_knightindex]->getBag()->checkFirstCanUseItem(army[last_knightindex]);
                        if(pd!=NULL){
                            pd->use(army[last_knightindex]);
                            army[last_knightindex]->getBag()->removeitem(army[last_knightindex]->getBag()->getHead(),pd->getItemType());
                            return true;
                        }
                        else{
                            return true;
                        }
                    }
                }
                else{
                    army[last_knightindex]->getBag()->removefirst3item();
                    army[last_knightindex]->setHp(army[last_knightindex]->getHp()-10);
                    if(army[last_knightindex]->getHp() <= 0){
                       return casehplore0();  
                    }
                    else{
                        BaseItem *pd=army[last_knightindex]->getBag()->checkFirstCanUseItem(army[last_knightindex]);
                        if(pd!=NULL){
                            pd->use(army[last_knightindex]);
                            army[last_knightindex]->getBag()->removeitem(army[last_knightindex]->getBag()->getHead(),pd->getItemType());
                            return true;
                        }
                        else{
                            return true;
                        }
                    }
                }
                }
            } 
        }
    }
    else if(opponent->getOpponentType()==QUEENOFCARDS){
        if(army[last_knightindex]->getLevel() >= opponent->getLevelO()){
            army[last_knightindex]->setGil(army[last_knightindex]->getGil() * 2);
            if(army[last_knightindex]->getGil() > 999){
                int gildu=army[last_knightindex]->getGil()-999;
                army[last_knightindex]->setGil(999);
            for(int i=last_knightindex-1;i>=0;i--){
                army[i]->setGil(army[i]->getGil()+gildu);
                gildu=army[i]->getGil()-999;
                if(gildu>0){
                    army[i]->setGil(999);
                }
                else{
                    break;
                }
            }
                return true;
            }
            else{
                return true;
            }
        }
        else{
            if(army[last_knightindex]->getKnightType()==PALADIN){
                return true;
            }
            else{
            army[last_knightindex]->setGil(army[last_knightindex]->getGil() * (1/2));
            return true;
            }
        }
    }
    else if(opponent->getOpponentType()==NINADERINGS){
        if(army[last_knightindex]->getKnightType()==PALADIN){
            int hp1o3=army[last_knightindex]->getMaxhp() * (1/3);
            int hp1o5=army[last_knightindex]->getMaxhp() * (1/5);
            if(army[last_knightindex]->getHp() < hp1o3){
                army[last_knightindex]->setHp(army[last_knightindex]->getHp()+hp1o5);
            }
            return true;
        }
        else{
        if(army[last_knightindex]->getGil() < 50){
            return true;
        }
        else{
            int hp1o3=(army[last_knightindex]->getMaxhp())/3;
            int hp1o5=(army[last_knightindex]->getMaxhp())/5;
            if(army[last_knightindex]->getHp() < hp1o3){
                army[last_knightindex]->setGil(army[last_knightindex]->getGil()-50);
                army[last_knightindex]->setHp(army[last_knightindex]->getHp()+hp1o5);
            }
            return true;
        }
        }
    }
    else if(opponent->getOpponentType()==DURIANGARDEN){
        army[last_knightindex]->setHp(army[last_knightindex]->getMaxhp());
        return true;
    }
    else if(opponent->getOpponentType()==OMEGAWEAPON){
        omegaMeet=1;
        if(((army[last_knightindex]->getHp()==army[last_knightindex]->getMaxhp())&&(army[last_knightindex]->getLevel()==10 ))||(army[last_knightindex]->getKnightType()==DRAGON)){
            army[last_knightindex]->setLevel(10);
            army[last_knightindex]->setGil(999);
            return true; 
        }
        else{
            army[last_knightindex]->setHp(0);
            return casehplore0();
        }
    }
    else {
        hadesMeet=1;
        if((army[last_knightindex]->getLevel()==10)||((army[last_knightindex]->getKnightType()==PALADIN)&&(army[last_knightindex]->getLevel()>=8))){
            if(hasPaladinShield()){
                return true;
            }
            else{
                PaladinShield=1;
                return true;
            }
        }
        else{
            army[last_knightindex]->setHp(0);
            return casehplore0();
        }
    }
}

bool ArmyKnights::adventure(Events * events){
    for(int i=0;i<events->count();i++){
        if(events->get(i)==1){
            if(fight(new MadBearOpponent(i,events->get(i)))){
                printInfo();
            }
            else{
                if(count()==0){return false;}
                else{
                    printInfo();
                }
            }
        }
        else if(events->get(i)==2){
            if(fight(new BanditOpponent(i,events->get(i)))){
                printInfo();
            }
            else{
                if(count()==0){return false;}
                else{
                    printInfo();
                }
            }
        }
        else if(events->get(i)==3){
            if(fight(new LordLupinOpponent(i,events->get(i)))){
                printInfo();
            }
            else{
                if(count()==0){return false;}
                else{
                    printInfo();
                }
            }
        }
        else if(events->get(i)==4){
            if(fight(new ElfOpponent(i,events->get(i)))){
                printInfo();
            }
            else{
                if(count()==0){return false;}
                else{
                    printInfo();
                }
            }
        }
        else if(events->get(i)==5){
            if(fight(new TrollOpponent(i,events->get(i)))){
                printInfo();
            }
            else{
                if(count()==0){return false;}
                else{
                    printInfo();
                }
            }
        }
        else if(events->get(i)==6){
            if(fight(new TornberyOpponent(i,events->get(i)))){
                printInfo();
            }
            else{
                if(count()==0){return false;}
                else{
                    printInfo();
                }
            }
        }
        else if(events->get(i)==7){
            if(fight(new QueenOfCardsOpponent(i,events->get(i)))){
                printInfo();
            }
        }
        else if(events->get(i)==8){
            if(fight(new NinaDeRingsOpponent(i,events->get(i)))){
                printInfo();
            }
        }
        else if(events->get(i)==9){
            if(fight(new DurianGardenOpponent(i,events->get(i)))){
                printInfo();
            }
        }
        else if(events->get(i)==10){
        if(OmegaMeet()==1){
            printInfo();
        }
        else{
            if(fight(new OmegaWeaponOpponent(i,events->get(i)))){
                printInfo();
            }
            else{
                if(count()==0){return false;}
                else{
                    printInfo();
                }
            }
        }
        }
        else if(events->get(i)==11){
        if(HadesMeet()==1){
            printInfo();
        }
        else {
            if(fight(new HadesOpponent(i,events->get(i)))){
                printInfo();
            }
            else{
                if(count()==0){return false;}
                else{
                    printInfo();
                }
            }
        }
        }
        else if(events->get(i)==112){
            int lkid=last_knightindex;
            for(int i=lkid;i>=0;i--){
                if(army[i]->getBag()->insertFirst(new PhoenixDownII())){break;}
            }
            printInfo();
        }
        else if(events->get(i)==113){
            int lkid=last_knightindex;
            for(int i=lkid;i>=0;i--){
                if(army[i]->getBag()->insertFirst(new PhoenixDownIII())){break;}
            }
            printInfo();
        }
        else if(events->get(i)==114){
            int lkid=last_knightindex;
            for(int i=lkid;i>=0;i--){
                if(army[i]->getBag()->insertFirst(new PhoenixDownIV())){break;}
            }
            printInfo();
        }
        else if(events->get(i)==95){
            PaladinShield=1;
            printInfo();
        }
        else if(events->get(i)==96){
            LancelotSpear=1;
            printInfo();
        }
        else if(events->get(i)==97){
            GuinevereHair=1;
            printInfo();
        }
        else if(events->get(i)==98){
            if(hasPaladinShield() && hasLancelotSpear() && hasGuinevereHair()){
                ExcaliburSword=1;
                printInfo();
            }
            else{
                printInfo();
            }
        }
        else{
            if(hasExcaliburSword()){
                printInfo();
                return true;
            }
            else if(hasPaladinShield() && hasLancelotSpear() && hasGuinevereHair()){
                int ultimeciaHp=5000;
                for(int i=last_knightindex;i>=0;i--){
                    if(knights_num==0){break;}
                    if(army[last_knightindex]->getKnightType()==DRAGON||army[last_knightindex]->getKnightType()==PALADIN||army[last_knightindex]->getKnightType()==LANCELOT){
                        int damage=army[last_knightindex]->getHp() * army[last_knightindex]->getLevel() * army[last_knightindex]->getKnightBaseDamage();
                        ultimeciaHp-=damage;
                        if(ultimeciaHp<=0){
                            last_knightindex=i;
                            break;
                        }
                        else{
                            knights_num--;
                        }
                    }
                }
                if(ultimeciaHp<=0){
                    printInfo();
                    return true;
                }
                else{
                    knights_num=0;
                    printInfo();
                    return false;
                }
            }
            else{
                knights_num=0;
                printInfo();
                return false;
            }
        }
}
}


/* * * END implementation of class ArmyKnights * * */

/* * * BEGIN implementation of class Events * * */
Events::Events(const string&file_events){
        ifstream inputfile_events;
        inputfile_events.open(file_events);
        string a1[2];
        for(int i=0;i<2;i++){
            getline(inputfile_events,a1[i]);
        }
        inputfile_events.close();
        stringstream ssin;
        ssin.str(a1[0]);
        ssin>>this->events_num;
        this->events_ar=new int[events_num];
        ssin.clear();
        ssin.str(a1[1]);
        int z=0;
        while(ssin.good()&&z<events_num){
            ssin>>events_ar[z];
            z++;
        }
    };
Events:: ~Events(){
        delete[] events_ar;
    };
int Events::count() const{
        return events_num;
    };
int Events::get(int i) const{
        return events_ar[i];
    };
/* * * END implementation of class Events * * */

/* * * BEGIN implementation of class KnightAdventure * * */
KnightAdventure::KnightAdventure() {
    armyKnights = nullptr;
    events = nullptr;
}

void KnightAdventure::loadEvents(const string &file_events){
    events=new Events(file_events);
}

void KnightAdventure::loadArmyKnights(const string &file_armyknights){
    armyKnights=new ArmyKnights(file_armyknights);
}

void KnightAdventure::run(){
    if(armyKnights->adventure(events)){
        armyKnights->printResult(true);
    }
    else{
        armyKnights->printResult(false);
    }
}

/* * * END implementation of class KnightAdventure * * */