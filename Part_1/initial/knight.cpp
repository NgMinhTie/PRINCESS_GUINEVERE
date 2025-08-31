#include "knight.h"

void display(int HP, int level, int remedy, int maidenkiss, int phoenixdown, int rescue) {
    cout << "HP=" << HP
        << ", level=" << level
        << ", remedy=" << remedy
        << ", maidenkiss=" << maidenkiss
        << ", phoenixdown=" << phoenixdown
        << ", rescue=" << rescue << endl;
}

class Knight{
public:
    int i;
    int HP, level, remedy, maidenkiss, phoenixdown, MAXHP, olevel, hit_hieu_ung_6 = 0, hit_hieu_ung_7 = 0;
    bool charter = false, meet_sukien18 = false, meet_sukien19 = false;
    string file_mush_ghost ,file_Asclepius_pack, file_merlin_pack, su_kien;
    int recuse = 1;

public:
bool checkPrime(int x){
    if(x < 2) return false;
    else if(x == 2) return true;
    else if(x % 2 == 0) return false;
    for (int i = 2; i * i <= x; i++) 
        if (x % i == 0) return false;
    return true;
}

    void checkphoenixdown(){
        if(HP <= 0 && phoenixdown <= 0){
            recuse = 0;
            return;
        }
        if(HP > 0) return;
        phoenixdown --;
        HP = MAXHP;

        if(hit_hieu_ung_7) level = olevel;
        hit_hieu_ung_6 = hit_hieu_ung_7 = 0;
    }

    void kiemtranam(){
        if(hit_hieu_ung_6 == 0) return;
        hit_hieu_ung_6 --;

        if(remedy){
            remedy -= 1;  
           hit_hieu_ung_6 = 0;          
        }

        if(hit_hieu_ung_6 == 0) HP *= 5;  
        if(MAXHP < HP) HP = MAXHP; 
    }

    void kiemtraech(){
        if(hit_hieu_ung_7 == 0) return;
        hit_hieu_ung_7 --;

        if(maidenkiss){
            maidenkiss -= 1;
            level = olevel;  
            hit_hieu_ung_7 = 0;       
        }

        if(hit_hieu_ung_7 == 0) level = olevel;
     
    }
public:
    Knight(string file_input){
        ifstream input(file_input);
        string temp;
        // r1
        getline(input, temp);
        stringstream ss(temp);
        ss >> HP >> level >> remedy >> maidenkiss >> phoenixdown;

        // row 2;
        getline(input, su_kien);
        
        // row 3
        getline(input, temp);
        stringstream ss1(temp);
        getline(ss1, file_mush_ghost, ',');
        getline(ss1, file_Asclepius_pack, ',');
        getline(ss1, file_merlin_pack);
        input.close();   
        thucthi();     
    }

    void _su_kien1_5(int x_su_kien){
        if(charter){
            level += level < 10;
        }
        else{
            int b = i % 10;
            int levelO = i > 6 ? (b > 5 ? b : 5 ) : b;

            if(levelO < level) level += level < 10;
            else if(levelO > level) HP -= x_su_kien* levelO; 
        }         
    }

    void _su_kien6(){
        if(charter){
            level += level < 10;
            level += level < 10;
            return;
        }

        int b = i % 10;
        int levelO = i > 6 ? (b > 5 ? b : 5 ) : b;

        if(levelO < level){
            level += level < 10;
            level += level < 10;
        }
        else if(levelO > level){
            if(remedy) remedy --;
            else{
                HP /= 5;
                if(HP == 0) HP = 1;
                hit_hieu_ung_6 = 4;
            }
        }     
    }

    void _su_kien7(){
        if(charter){
            level += level < 10;
            level += level < 10;
            return;
        }

        int b = i % 10;
        int levelO = i > 6 ? (b > 5 ? b : 5 ) : b;

        if(levelO < level){
            level += level < 10;
            level += level < 10;
        }
        else if(levelO > level){
            hit_hieu_ung_7 = 4;
            olevel = level;
            level = 1;
        }       
    }

    void _su_kien11(){
        int n1 = ((level +phoenixdown) % 5 + 1) * 3, s1 = 0;
        s1 += n1*(100-n1);
        HP+=s1 % 100 + 1;
        while(!checkPrime(HP)) HP++;
    }

    void _su_kien12(){
        int f1 = 1, f2 = 2;
        while(HP > f2){
            f2 += f1;
            f1 = f2 - f1;
        }
        
        HP = f1;
    }

    void _su_kien18(){ 
        ifstream input(file_merlin_pack); 
        int n9;
        string s;
        getline(input, s);
        n9 = stoi(s);
        for(int i = 0; i < n9; i++){
            int count = 0;
            getline(input, s);
            HP += (s.find("Merlin") != -1 || s.find("merlin") != -1);
            count += (s.find('M') != -1 || s.find('m') != -1);
            count += (s.find('E') != -1 || s.find('e') != -1);
            count += (s.find('R') != -1 || s.find('r') != -1);
            count += (s.find('L') != -1 || s.find('l') != -1);
            count += (s.find('I') != -1 || s.find('i') != -1);
            count += (s.find('N') != -1 || s.find('n') != -1);
            if(count == 6) HP += 2;            
        }
    } 

    void _su_kien19(){ 
        ifstream inp(file_Asclepius_pack); 
        int r1, c1, x;

        inp >> r1 >> c1;

        for(int i = 0; i < r1; i++){
            int c = 0;
            for(int j = 0; j < c1; j++){
                inp >> x;
                if(c == 3) continue;
                c += bool(x == 16 || x == 17 || x == 18);

                if(x == 16 && remedy < 99) remedy ++;
                else if(x == 17 && maidenkiss < 99)  maidenkiss ++;
                else if(x == 18 && phoenixdown < 99) phoenixdown ++;
            }
        }
    }     


    void _su_kien13(string s){
        int arr[101], n2;

        ifstream input(file_mush_ghost); 
        input >> n2;
        string temp;
        int maxi = 0 , mini = 0;
        for(int i = 0; i < n2; i++){
            getline(input, temp, ',');
            arr[i] = stoi(temp);
            if(arr[i] >= arr[maxi]) maxi = i;
            if(arr[i] <= arr[mini]) mini = i;
        }

        int m[5] = {0,0,-5,0,-12};

        m[1] = maxi + mini;

    
        // 2
        int i = 1;
        while(i < n2 && arr[i-1] < arr[i]) i ++;

        if(i == n2) m[2] = arr[n2-1] + n2 - 1;
        int index = i;

        while(i < n2 && arr[i-1] > arr[i]) i ++;

        if(i == n2) m[2] = arr[index - 1] + index - 1;

        // 3
        int max2i = 0 , min2i = 0;
        for(int i = 0; i < n2; i++){
            arr[i] = (17*abs(arr[i])+9)%257;
            if(arr[i] > arr[max2i]) max2i = i;
            if(arr[i] < arr[min2i]) min2i = i;
        }
        m[3] = max2i + min2i;

        // 4
        if(n2 == 2){
            if(arr[0] < arr[1]) m[4] = arr[0];
            else if(arr[0] > arr[1]) m[4] = arr[1] + 1;
        }
        else if(n2 >= 3){
            int a = arr[0], b = arr[1], c = arr[2];
            if(!(a == b && a == c)){
                if((b > a && a >= c) || (c > a && a >= b) || (b == c && a < c)) m[4] = arr[0];
                else if((b > a && b < c) || (b >= c && b < a) || (a == c && a > b) ) m[4] = arr[1] + 1;
                else m[4] = arr[2] + 2;
            }
        }
    
        for(char i : s){
            if(i == '1') HP -= m[1];
            else if(i == '2') HP -= m[2];
            else if(i == '3') HP -= m[3];
            else if(i == '4') HP -= m[4];

            checkphoenixdown();
            if(this->recuse == 0) return;
        
        }
    }

    void thucthi(){
        MAXHP =  HP;
        if(MAXHP == 999 || checkPrime( MAXHP)) charter = true;
        stringstream ss(su_kien);
        string temp;
        i = 0;
        ss >> temp;
        while(true){
            this->i ++ ;
            string su_kien;
            su_kien += temp[0];
            if(temp[1] != '\r' && temp[1] != '\0') su_kien += temp[1];
            if(su_kien == "0") break;
            else if(su_kien == "1") this->_su_kien1_5(10);
            else if(su_kien == "2") this->_su_kien1_5(15);
            else if(su_kien == "3") this->_su_kien1_5(45);
            else if(su_kien == "4") this->_su_kien1_5(75);
            else if(su_kien == "5") this->_su_kien1_5(95);
            else if(su_kien == "6" && hit_hieu_ung_6 == 0 && hit_hieu_ung_7 == 0) this->_su_kien6();
            else if(su_kien == "7" && hit_hieu_ung_6 == 0 && hit_hieu_ung_7 == 0) this->_su_kien7();
            else if(su_kien == "11") this->_su_kien11();
            else if(su_kien == "12") this->_su_kien12();
            else if(su_kien == "13") this->_su_kien13(temp.substr(2));
            else if(su_kien == "15" && remedy < 99) remedy ++;
            else if(su_kien == "16" && maidenkiss < 99) maidenkiss ++;
            else if(su_kien == "17" && phoenixdown < 99) phoenixdown ++;
            else if(su_kien == "18" && !meet_sukien18){
                this->_su_kien18();
                meet_sukien18 = true;
            }
            else if(su_kien == "19" && !meet_sukien19){
                this->_su_kien19();
                meet_sukien19 = true;
            }
            else if(su_kien == "99") {
                if(charter && level >= 8 || level == 10) level = 10; 
                else recuse = 0;
            }

            this->checkphoenixdown();
            if(recuse == 0) return;
            this->kiemtraech();
            this->kiemtranam();

            if(HP > MAXHP) HP = MAXHP;
            if(ss >> temp) display(HP, level, remedy, maidenkiss, phoenixdown, -1);
            else return;
        }
    }

};

void adventureToKoopa(string file_input, int & HP, int & level, int & remedy, int & maidenkiss, int & phoenixdown, int & rescue) {
    Knight knight(file_input);
    display(knight.HP, knight.level, knight.remedy, knight.maidenkiss, knight.phoenixdown, knight.recuse);
}