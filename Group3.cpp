#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <sstream>
#include <string>
#include <fstream>
 using namespace std;
 class account{
    private:
        string username,password;
    public:
        account(){}
        account(string username,string password){
            this->username = username;
            this->password = password;
        }
        string getUsername(){
            return this->username;
        }
        string getPass(){
            return this->password;
        }
 };
 
 class list_Account {
public:
    vector<account> v;

    // Constructor: thêm sẵn 1 tài khoản mặc định
    list_Account() {
        v.push_back(account("admin", "123"));
    }

    // Phương thức đăng ký tài khoản
    void registerAccount() {
        string user, pass;
        cout << "Nhap ten dang ky: ";
        cin >> user;

        // Kiểm tra trùng tài khoản
        for (auto acc : v) {
            if (acc.getUsername() == user) {
                cout << "Tai khoan da ton tai!" << endl;
                return;
            }
        }

        cout << "Nhap mat khau: ";
        cin >> pass;
        v.push_back(account(user, pass));
        cout << "Dang ky thanh cong!" << endl;
    }

    // Phương thức đăng nhập
    bool login() {
        string user, pass;
        cout << "Nhap ten dang nhap: ";
        cin >> user;
        cout << "Nhap mat khau: ";
        cin >> pass;

        for (auto acc : v) {
            if (acc.getUsername() == user && acc.getPass() == pass) {
                cout << "Dang nhap thanh cong!" << endl;
                return true;
            }
        }
        return false;
    }
};
 // Lớp cơ sở SportField đại diện cho một sân thể thao chung
 class SportField{
    private:
       string ID;               // Mã sân
       string field_Type;       // Loại sân (bóng đá, tennis, bóng chuyền, ...)
       int area;                // Diện tích sân
       string status;           // Trạng thái sân (Còn trống / Đã đặt)
    public:
    // Constructor mặc định
       SportField(){}
    
     // Constructor đầy đủ tham số
       SportField(string ID, string field_Type, int area, string status){
        this->ID = ID;
        this->field_Type = field_Type;
        this->area = area;
        this->status = status;
       }

    // Hàm ảo: Cho phép lớp dẫn xuất override để nhập thông tin riêng
       virtual void inputinfor(){
        cout <<"Nhap ID: "; 
        cin >> ID;
        cin.ignore();
        cout <<"Nhap Loai san: "; 
        getline(cin,field_Type);
        cout <<"Nhap dien tich san: "; 
        cin >> area;
        cin.ignore();
        cout <<"Nhap trang thai(Con trong hoac Da dat): "; 
        getline(cin,status);
       }

     // Hàm ảo: Cho phép lớp dẫn xuất override để xuất thông tin riêng
       virtual void outputinfor(){
        cout << left 
             << setw(5) << this->ID
             << setw(15) << this->field_Type 
             << setw(15) << this->area;
       }

    // Getter: Lấy ID của sân
       string getID(){
        return this->ID;
       }
       string reverseStatus(){
        for (int i = 0;i < status.length();i++){
            status[i] = tolower(status[i]);
        }
        return status;
       }
    // Getter: Lấy loại sân
       string getField_Type(){
        return this->field_Type;
       }

    // Getter: Lấy diện tích sân
       int getArea(){
        return this->area;
       }
     // Getter: Lấy trạng thái sân
       string getStatus(){
        return this->status;
       }

    // Setter: Cập nhật trạng thái sân
       void setStatus(string status){
        this->status = status;
       }
    
     // Hàm ảo: Tính tiền thuê sân, sẽ được override trong lớp con
       virtual double rentalPrice(){
         return 0;
       }
    // Hàm ảo: Lấy chất lượng sân, sẽ được override trong lớp con
       virtual string getQuality(){
        return "";
       }
     virtual string getMatSan(){
        return "";
     }

     virtual string getThongSo(){
        return "";
     }

    // Destructor ảo: Bảo đảm hủy đúng lớp con khi xóa qua con trỏ lớp cha
       virtual ~SportField(){}
 };

 // Lớp FootballField kế thừa từ SportField, đại diện cho sân bóng đá
 class FootballField : public SportField{
    private:
        string grassType;       // Loại cỏ (Tự nhiên hoặc Nhân tạo)
        string capacity;           // Sức chứa của sân (số người)
        string quality;         // Chất lượng sân (Tốt hoặc Trung bình)
    public:

    // Constructor mặc định
        FootballField(){}

    // Override hàm nhập thông tin từ lớp cha + thêm thông tin riêng của sân bóng đá
        void inputinfor(){
            SportField :: inputinfor();
            cout <<"Nhap loai co(Tu nhien hoac Nhan tao): "; 
            getline(cin,grassType);
            cout <<"Nhap suc chua: "; 
            cin >> capacity;
            cin.ignore();
            cout <<"Nhap chat luong san(Tot hoac Trung binh): ";
            getline(cin,quality);
        }
    
        string getMatSan(){
        return this->grassType;
        }

        string getThongSo(){
        return this->capacity;
     }
    // Override hàm tính tiền thuê sân, tùy theo loại cỏ và chất lượng
        double rentalPrice(){
            double tien = 0;
            string s1 = quality;
            string s2 = grassType;

             // Chuyển chất lượng và loại cỏ về chữ thường để so sánh không phân biệt hoa/thường
            for (int i = 0;i < s1.length();i++){
                s1[i] = tolower(s1[i]);
            }
            for (int i = 0;i < s2.length();i++){
                s2[i] = tolower(s2[i]);
            }
            // Tính giá thuê theo bảng giá đã quy định
            if (s1 == "tot" && s2 == "nhan tao"){
                tien += 200000;
            } else if (s1 == "trung binh" && s2 =="nhan tao"){
                tien += 180000;
            } else if (s1 == "tot" && s2 == "tu nhien"){
                tien += 220000;
            } else if (s1 == "trung binh" && s2 == "tu nhien"){
                tien += 170000;
            }
            return tien;
        }
    // Trả về chất lượng sân (dùng cho sắp xếp/tìm kiếm nếu cần)
        string getQuality(){
            return this->quality;
        }
    
    // Override hàm xuất thông tin, bao gồm cả thông tin riêng của sân bóng đá
        void outputinfor(){
            SportField ::outputinfor();
            cout << left 
                 << setw(15) << grassType 
                 << setw(20) <<capacity 
                 <<setw(15) << quality 
                 << setw(10) << rentalPrice() 
                 << setw(15) << getStatus() << endl;

        }
 };
    // Lớp VolleyBallField kế thừa từ SportField, đại diện cho sân bóng chuyền
 class VolleyBallField : public SportField{
    private:
        string floorType;       // Loại nền sân (Nền gỗ hoặc Nền bê tông)
        string roofType;        // Có mái che hay không
        string Quality;         // Chất lượng sân (Tốt hoặc Trung bình)
    public:

    // Override hàm nhập thông tin: thêm thông tin riêng của sân bóng chuyền
        void inputinfor(){
            SportField ::inputinfor();
            cout <<"Nhap loai nen cua san(Nen go hoac Nen be tong): "; 
            getline(cin,floorType);
            cout <<"Co mai che khong: "; 
            getline(cin,roofType);
            cout <<"Nhap Chat luong(Tot hoac Trung binh): "; 
            getline(cin,Quality);
        }

        string getMatSan(){
        return this->floorType;
     }
     string getThongSo(){
        return this->roofType;
     }
    // Override hàm tính tiền thuê sân dựa trên chất lượng và loại nền
        double rentalPrice(){
            double tien = 0;
            string s1 = this->Quality;
            string s2 = floorType;
             // Chuyển chữ về dạng thường để so sánh không phân biệt hoa/thường
            for (int i = 0;i < s1.length();i++){
                s1[i] = tolower(s1[i]);
            }
            for (int i = 0;i < s2.length();i++){
                s2[i] = tolower(s2[i]);
            }      
            // Tính giá thuê theo bảng giá đã quy định     
            if (s1 == "tot" && floorType == "nen go"){
                tien += 150000;
            } else if (s1 == "trung binh" && s2 =="nen go"){
                tien += 130000;
            } else if (s1 == "tot" && s2 == "nen be tong"){
                tien += 100000;
            } else if (s1 == "trung binh" && s2 == "nen be tong"){
                tien += 90000;
            }
            return tien;
        }
    // Trả về chất lượng sân (phục vụ sắp xếp, tìm kiếm,...)
        string getQuality(){
            return this->Quality;
        }
    // Override hàm xuất thông tin: xuất thêm thông tin riêng của sân bóng chuyền
        void outputinfor(){
            SportField ::outputinfor();
            cout << left << setw(15) << floorType 
                 << setw(20) << roofType 
                 << setw(15) << Quality 
                 << setw(10) << rentalPrice() 
                 << setw(15) << getStatus() << endl;
        }
 };
    // Lớp TenisField kế thừa từ SportField, đại diện cho sân tennis
 class TenisField : public SportField{
    private:
        string roofType;        // Mái che (có hoặc không)
        string surFace;         // Loại nền sân (Nền gỗ hoặc Nền cỏ)
        string Quality;         // Chất lượng sân (Tốt hoặc Trung bình)
    public:
    // Override hàm nhập thông tin: nhập thêm dữ liệu riêng cho sân tennis
        void inputinfor(){
            SportField ::inputinfor();
            cout <<"Nhap loai nen cua san(Nen go hoac Nen co): "; 
            getline(cin,surFace);
            cout <<"Co mai che khong: "; 
            getline(cin,roofType);
            cout <<"Nhap chat luong(Tot hoac Trung binh): ";
            getline(cin,Quality);
        }

        string getMatSan(){
        return this->surFace;
     }
     string getThongSo(){
        return this->roofType;
     }
    // Override hàm tính tiền thuê sân dựa trên chất lượng và loại nền
        double rentalPrice(){
            double tien = 0;
            string s1 = Quality;
            string s2 = surFace;
            // Chuẩn hóa dữ liệu đầu vào về chữ thường để so sánh chính xác
            for (int i = 0;i < s1.length();i++){
                s1[i] = tolower(s1[i]);
            }
            for (int i = 0;i < s2.length();i++){
                s2[i] = tolower(s2[i]);
            }
            // Tính giá thuê theo bảng giá đã quy định
            if (s1 == "tot" && s2 == "nen go"){
                tien += 150000;
            } else if (s1 == "trung binh" && s2 =="nen go"){
                tien += 130000;
            } else if (s1 == "tot" && s2 == "nen co"){
                tien += 100000;
            } else if (s1 == "trung binh" && s2 == "nen co"){
                tien += 90000;
            }
            return tien;
        }

        // Trả về chất lượng sân (phục vụ tìm kiếm, sắp xếp,...)
        string getQuality(){
            return this->Quality;
        }

        // Override hàm xuất thông tin: hiển thị đầy đủ thông tin sân tennis
         void outputinfor(){
            SportField ::outputinfor();
            cout << left << setw(15) << surFace 
                 << setw(20) << roofType 
                 << setw(15) << Quality 
                 << setw(10) << rentalPrice() 
                 << setw(15) << getStatus() << endl;
         }
 };
    // Lớp PickleballField kế thừa từ lớp SportField, dùng để quản lý sân chơi Pickleball
     class PickleballField : public SportField{
        private:
         // Các thuộc tính riêng của sân Pickleball
            string surFace;
            string Quality;
            string roofType;
        public:
        // Hàm nhập thông tin sân Pickleball
        void inputinfor(){
            SportField::inputinfor();
            cout <<"Nhap loai nen cua san(Nen be tong hoac Nen nhua): ";  
            getline(cin, surFace);
            cout <<"Co mai che hay khong: "; 
            getline(cin, roofType);
            cout <<"Nhap chat luong san(Tot hoac Trung Binh): "; 
            getline(cin, Quality);
        }
        string getMatSan(){
        return this->surFace;
     }
        string getThongSo(){
            return this->roofType;
        }
        // Hàm tính giá thuê sân Pickleball dựa trên chất lượng và loại nền
        double rentalPrice(){
            double tien = 0;
            // Chuyển tất cả chuỗi thành chữ thường để dễ so sánh
            string s1 = Quality;
            string s2 = surFace;
            for(int i = 0;i < s1.length(); i++){
                s1[i] = tolower(s1[i]);
            }
            for(int i = 0; i < s2.length(); i++){
                s2[i] = tolower(s2[i]);
            }
            // Xác định giá thuê theo các trường hợp kết hợp
            if (s1 == "tot" && s2 == "nen nhua"){
                tien += 180000;
            } else if (s1 == "trung binh" && s2 =="nen nhua"){
                tien += 150000;
            } else if (s1 == "tot" && s2 == "nen be tong"){
                tien += 110000;
            } else if (s1 == "trung binh" && s2 == "nen be tong"){
                tien += 80000;
            }
            return tien;
        }
        // Hàm trả về chất lượng sân
        string getQuality(){
            return this->Quality;
        }
        // Hàm xuất thông tin chi tiết sân Pickleball
         void outputinfor(){
            SportField ::outputinfor();
            cout << left << setw(15) << surFace 
                 << setw(20) << roofType 
                 << setw(15) << Quality 
                 << setw(10) << rentalPrice() 
                 << setw(15) << getStatus() << endl;
         }
 };
 // Lớp BadmintonField kế thừa từ SportField, dùng để quản lý sân cầu lông
 class BadmintonField : public SportField{
    private:
        // Các thuộc tính riêng của sân cầu lông
        string floorType, airCondition, quality;
    public:
        // Hàm nhập thông tin sân cầu lông
        void inputinfor(){
            SportField ::inputinfor();
            cout<<"nhap loai nen cua san (Nen tham hoac Nen Be tong): "; 
            getline(cin, floorType);
            cout<<"co dieu hoa khong (Co hoac Khong): "; 
            getline(cin, airCondition);
            cout<<"Nhap chat luong(Tot hoac Trung binh): "; 
            getline(cin, quality);
        }
            string getMatSan(){
                return this->floorType;
             }
            string getThongSo(){
                return this->airCondition;
        }
        // Hàm tính giá thuê sân dựa trên các thuộc tính
        double rentalPrice(){
            double tien = 0;
            // Đưa tất cả các chuỗi về chữ thường để so sánh không phân biệt hoa thường
            string s1 = quality;
            string s2 = floorType;
            string s3 = airCondition;
            for(int i=0; i < s1.length(); i++){
                s1[i] = tolower(s1[i]);
            }
             for(int i=0; i < s2.length(); i++){
                s2[i] = tolower(s2[i]);
            }
             for(int i=0; i < s3.length(); i++){
                s3[i] = tolower(s3[i]);
            }
            // Xác định giá thuê dựa vào các trường hợp kết hợp
            if(s1 == "tot" && s2 == "nen tham" && s3 == "co"){
                tien += 350000;
            }else if(s1 == "tot" && s2 == "nen tham" && s3 == "khong"){
                tien += 300000;
            }else if(s1 == "tot" && s2 == "nen be tong" && s3 == "co"){
                tien += 280000;
            }else if(s1 == "tot" && s2 == "nen be tong"  && s3 == "khong"){
                tien += 240000;
            }else if(s1 == "trung binh" && s2 == "nen tham" && s3 == "co"){
                tien += 200000;
            }else if(s1 == "trung binh" && s2 == "nen tham" && s3 == "khong"){
                tien += 170000;
            }else if(s1 == "trung binh" && s2 == "nen be tong" && s3 == "co"){
                tien += 140000;
            }else if(s1 == "trung binh" && s2 == "nen be tong" && s3 == "khong"){
                tien += 110000;
            }
            return tien;
        }
         // Hàm trả về chất lượng sân
        string getQuality(){
            return this->quality;
        }
        // Hàm xuất thông tin đầy đủ của sân badminton
        void outputinfor(){
            SportField ::outputinfor();
            cout<< left << setw(15) << floorType
                << setw(20) << airCondition
                << setw(15) << quality 
                << setw(10) << rentalPrice() 
                << setw(15) << getStatus() << endl;
        }
};
 /* Hàm so sánh theo chất lượng sân tăng dần (A < B theo thứ tự chữ cái)
    Dùng trong sắp xếp danh sách các sân thể thao theo chất lượng (ví dụ: Trung bình < Tốt) */
 bool cmp1(SportField *a, SportField *b){
    return a->getQuality() < b->getQuality();
 }

 /* Hàm so sánh theo giá thuê giảm dần (A > B)
    Dùng trong sắp xếp danh sách các sân thể thao theo giá thuê (giá cao đứng trước) */
 bool cmp2(SportField *a, SportField *b){
    return a->rentalPrice() > b->rentalPrice();
 }
 class ListSportField{
    public:
    // Con trỏ đến vector chứa danh sách các con trỏ trỏ đến đối tượng SportField
        vector<SportField*> *v = new vector<SportField*>();
        SportField *a;
    // Nhập dữ liệu cho danh sách sân thể thao thông qua menu lựa chọn
    void input(){
        int chon;
        while(1){
        cout <<endl;
        cout <<"1.Nhap 1 san bong da"<<endl;
        cout <<"2.Nhap 1 san bong chuyen"<<endl;
        cout <<"3.Nhap 1 san tenis"<<endl;
        cout <<"4.Nhap 1 san pickleball"<<endl;
        cout <<"5.Nhap 1 san cau long"<<endl;
        cout <<"6.Thoat"<<endl;
        cout <<"Chon: "; 
        cin >> chon;
        if (chon == 6){
            break;
        } else if (chon == 1){
                a = new FootballField();
                a->inputinfor();
                v->push_back(a);
        } else if (chon == 2){
                a = new VolleyBallField();
                a->inputinfor();
                v->push_back(a);
        } else if (chon == 3){
                a = new TenisField();
                a->inputinfor();
                v->push_back(a);
        } else if (chon == 4){
            a = new PickleballField();
            a->inputinfor();
            v->push_back(a);
        } else if (chon == 5){
            a = new BadmintonField();
            a->inputinfor();
            v->push_back(a);
        }
        }
    }

    // Xuất danh sách toàn bộ các sân thể thao
    void output(){
        cout <<"DANH SACH TAT CA CAC SAN"<<endl;
        cout << left << setw(5) << "ID" 
             << setw(15) << "LOAI SAN" 
             << setw(15) << "DIEN TICH"
             << setw(15) << "MAT SAN" 
             << setw(20) <<"MAI/SUCCHUA/DH" 
             <<setw(15) << "CHAT LUONG" 
             << setw(10) << "GIA THUE" 
             << setw(15) << "TRANG THAI" << endl;
        for (SportField *x : *v){
            x->outputinfor();
        }
    }
    // Xuất danh sách các sân bóng đá
    void outputFootball() {
        cout <<"DANH SACH SAN DA BONG"<<endl;
        cout << left << setw(5) << "ID" 
             << setw(15) << "LOAI SAN" 
             << setw(15) << "DIEN TICH"
             << setw(15) << "MAT SAN" 
             << setw(20) << "SUCCHUA"
             << setw(15) << "CHAT LUONG" 
             << setw(10) << "GIA THUE" 
             << setw(15) << "TRANG THAI" << endl;

        for (SportField* field : *v) {
        //Co gang ep kieu tu SportField* sang FootballField*
        FootballField* fb = dynamic_cast<FootballField*>(field);
        // ep kieu thanh cong thi se != nullptr va goi ra 
        if (fb != nullptr) { 
            fb->outputinfor();
        }
    }
}
    // Xuất danh sách các sân bóng chuyền
    void outputVolleyball(){
        cout <<"DANH SACH SAN BONG CHUYEN"<<endl;
        cout << left << setw(5) << "ID" 
             << setw(15) << "LOAI SAN" 
             << setw(15) << "DIEN TICH"
             << setw(15) << "MAT SAN" 
             << setw(20) << "MAI"
             << setw(15) << "CHAT LUONG" 
             << setw(10) << "GIA THUE" 
             << setw(15) << "TRANG THAI" << endl;
        for (SportField* field : *v){
            //Co gang ep kieu tu SportField* sang VolleyballField*
            VolleyBallField* vl = dynamic_cast<VolleyBallField*>(field);
            // ep kieu thanh cong thi se != nullptr va goi ra 
            if (vl != nullptr){
                vl->outputinfor();
            }
        }
    }
    // Xuất danh sách các sân tennis
    void outputTenis() {
        cout <<"DANH SACH SAN TENIS"<<endl;
        cout << left << setw(5) << "ID" 
             << setw(15) << "LOAI SAN" 
             << setw(15) << "DIEN TICH"
             << setw(15) << "MAT SAN" 
             << setw(20) << "MAI"
             << setw(15) << "CHAT LUONG" 
             << setw(10) << "GIA THUE" 
             << setw(15) << "TRANG THAI" << endl;

        for (SportField* field : *v) {
            //Co gang ep kieu tu SportField* sang TenisField*
        TenisField* tn = dynamic_cast<TenisField*>(field);
        // ep kieu thanh cong thi se != nullptr va goi ra 
        if (tn != nullptr) {
            tn->outputinfor();
        }
    }
    cout << endl;
}
    // Xuất danh sách các sân pickleball
void outputPickleball() {
        cout <<"DANH SACH SAN PICKLEBALL"<<endl;
        cout << left << setw(5) << "ID" 
             << setw(15) << "LOAI SAN" 
             << setw(15) << "DIEN TICH"
             << setw(15) << "MAT SAN" 
             << setw(20) << "MAI"
             << setw(15) << "CHAT LUONG" 
             << setw(10) << "GIA THUE" 
             << setw(15) << "TRANG THAI" << endl;

        for (SportField* field : *v) {
            //Co gang ep kieu tu SportField* sang PickleballField*
        PickleballField* pk = dynamic_cast<PickleballField*>(field);
        // ep kieu thanh cong thi se != nullptr va goi ra 
        if (pk != nullptr) {
            pk->outputinfor();
        }
    }
}
    // Xuất danh sách các sân badminton
void outputBadminton() {
        cout <<"DANH SACH SAN CAU LONG"<<endl;
        cout << left << setw(5) << "ID" 
             << setw(15) << "LOAI SAN" 
             << setw(15) << "DIEN TICH"
             << setw(15) << "MAT SAN" 
             << setw(20) << "DIEUHOA"
             << setw(15) << "CHAT LUONG" 
             << setw(10) << "GIA THUE" 
             << setw(15) << "TRANG THAI" << endl;

        for (SportField* field : *v) {
            //Co gang ep kieu tu SportField* sang BadmintonField*
        BadmintonField* bd = dynamic_cast<BadmintonField*>(field);
        // ep kieu thanh cong thi se != nullptr va goi ra 
        if (bd != nullptr) {
            bd->outputinfor();
        }
    }
}
    // Thêm sân bóng đá mới
    void addFieldFootball(){
        SportField *new_fb = new FootballField;
        cout <<"Nhap thong tin san bong da muon them: "<<endl;
        new_fb->inputinfor();
        v->push_back(new_fb);
    }
    // Thêm sân bóng chuyền mới
    void addFieldVolleyball(){
        SportField *new_vl = new VolleyBallField;
        cout <<"Nhap thong tin san bong chuyen muon them: "<<endl;
        new_vl->inputinfor();
        v->push_back(new_vl);
    }
    // Thêm sân tennis mới
    void addFieldTenis(){
        SportField *new_tn = new TenisField;
        cout <<"Nhap thong tin san tenis muon them:"<<endl;
        new_tn->inputinfor();
        v->push_back(new_tn);
    }
    // Thêm sân pickleball mới
    void addFieldPickleball(){
        SportField *new_fb = new PickleballField;
        cout <<"Nhap thong tin san pickleball  muon them: "<<endl;
        new_fb->inputinfor();
        v->push_back(new_fb);
    }
    // Thêm sân badminton mới
    void addFieldBadminton(){
        SportField *new_fb = new BadmintonField;
        cout <<"Nhap thong tin san cau long muon them: "<<endl;
        new_fb->inputinfor();
        v->push_back(new_fb);
    }
    // Xoá sân theo ID
    void removeFieldByID(string& id) {
        // for (int i = 0;i < id.length();i++){
        //     id[i] = tolower(id[i]);
        // }
    auto it = v->begin();
    while (it != v->end()) {
        string tmp = (*it)->getID();
        for (int i = 0;i < tmp.length();i++){
            tmp[i] = tolower(tmp[i]);
        }
        if (tmp == id) {
            delete *it;            
            it = v->erase(it);     
            cout << "Da xoa san co ID: " << id << endl;
            return;
        } else {
            ++it;
        }
    }
    cout << "Khong tim thay san co ID: " << id << endl;
    }
    // Sắp xếp danh sách theo chất lượng (tăng dần)
    void sortByQuality(){
        sort(v->begin(),v->end(),cmp1);
        output();
    }
     // Sắp xếp danh sách theo giá thuê (giảm dần)
    void sortByPrice(){
        sort(v->begin(),v->end(),cmp2);
        output();
    }
    // Tìm kiếm sân theo chất lượng
    void findFieldByQuality(const string& chatluong){
        cout <<"DANH SACH TAT CA CAC SAN DUOC TIM THAY"<<endl;
        cout << left << setw(5) << "ID" 
             << setw(15) << "LOAI SAN" 
             << setw(15) << "DIEN TICH"
             << setw(15) << "MAT SAN" 
             << setw(20) <<"MAI/SUCCHUA/DH" 
             <<setw(15) << "CHAT LUONG" 
             << setw(10) << "GIA THUE" 
             << setw(15) << "TRANG THAI" << endl;
        for(SportField *x : *v){
            string tmp = x->getQuality();
            for (int i = 0;i < tmp.length();i++){
                tmp[i] = tolower(tmp[i]);
            }
            if (tmp == chatluong){
                x->outputinfor();
            } 
        }
    }
    // Tìm kiếm sân theo giá thuê
    void findFieldByPrice(const double& gia){
        cout <<"DANH SACH TAT CA CAC SAN DUOC TIM THAY"<<endl;
        cout << left << setw(5) << "ID" 
             << setw(15) << "LOAI SAN" 
             << setw(15) << "DIEN TICH"
             << setw(15) << "MAT SAN" 
             << setw(20) <<"MAI/SUCCHUA/DH" 
             <<setw(15) << "CHAT LUONG" 
             << setw(10) << "GIA THUE" 
             << setw(15) << "TRANG THAI" << endl;
        for (SportField *x : *v){
            if (x->rentalPrice() == gia){
                x->outputinfor();
            } 
        }
    }
     // Đặt sân theo ID với số giờ cụ thể
    void datSanTheoID(const string& id, int gio){
        for (SportField *x : *v){
            string tmp = x->getID();
            string tmp2 = x->getStatus();
            for (int i = 0;i < tmp.length();i++){
                tmp[i] = tolower(tmp[i]);
            }
            for (int i = 0;i < tmp2.length();i++){
                tmp2[i] = tolower(tmp2[i]);
            }
            if (tmp == id){
                if (tmp2 == "da dat"){
                    cout <<"San nay da co nguoi dat !!"<<endl;
                    return;
                } 
                x->setStatus("da dat");
                double gia = x->rentalPrice() * gio;
                cout <<"Dat san thanh cong !!"<<endl;
                cout <<"Gia tien cua ban la: "<< gia <<" VND"<<endl;
                return;
            } 
        }
        cout <<"Khong tim thay san co ID "<< id << endl;
    }
    // Huỷ đặt sân theo ID
    void huySanTheoID(const string& id){
        for (SportField *x : *v){
            string tmp = x->getID();
            for (int i = 0;i < tmp.length();i++){
                tmp[i] = tolower(tmp[i]);
            }
            if (tmp == id){
                if (x->getStatus() == "con trong") {
                    cout <<"Khong the huy vi san chua duoc dat" << endl;
                } else {
                    x->setStatus("con trong");
                    cout <<"Huy san da dat thanh cong !!" << endl;
            }
            return;
        }
    }
    cout <<"Khong tim thay san co ID: " << id << endl;
}
void saveFile(){
    fstream fo("listSportField.txt",ios::out);
    if (fo.is_open()){
        fo <<"DANH SACH TAT CA CAC SAN"<<endl;
        fo << left << setw(5) << "ID" 
             << setw(15) << "LOAI SAN" 
             << setw(15) << "DIEN TICH"
             << setw(15) << "MAT SAN" 
             << setw(20) <<"MAI/SUCCHUA/DH" 
             <<setw(15) << "CHAT LUONG" 
             << setw(10) << "GIA THUE" 
             << setw(15) << "TRANG THAI" << endl;
             for (int i = 0;i < v->size();i++){
                SportField* sf = (*v)[i];
                fo << std::left << std::setw(5) << sf->getID()
               << std::setw(15) << sf->getField_Type()
               << std::setw(15) << sf->getArea()
               << std::setw(15) << sf->getMatSan()
               << std::setw(20) << sf->getThongSo()
               << std::setw(15) << sf->getQuality()
               << std::setw(10) << sf->rentalPrice()
               << std::setw(15) << sf->getStatus()
               << std::endl;
             }
             cout <<"DOC FILE THANH CONG !!" << endl;
             fo.close();
    } else {
        cout <<"Khong tao duoc file" << endl;
    }
}
    void readFile(){
        fstream fi("listSportField.txt",ios::in);
        string list = "";
        if (fi.is_open()){
            while(!fi.eof()){
                getline(fi,list);
                cout << list << endl;
            }
            cout <<"GHI FILE THANH CONG"<<endl;
            fi.close();
        } else {
            cout <<"Khong mo duoc file" << endl;
        }
    }
     // Hàm huỷ (destructor): giải phóng bộ nhớ cấp phát động
    ~ListSportField() {
    for (SportField* x : *v) {
        delete x;
        }
       delete v;
    }
 };
  int main(){
    list_Account dn; // Đối tượng dùng để quản lý đăng nhập và đăng ký tài khoản
    int chon;
    // Vòng lặp menu chính của chương trình
     while(2){
        cout <<"HE THONG QUAN LY CAC SAN THE THAO"<<endl;
        cout <<"1.Login"<<endl;
        cout <<"2.Regester"<<endl;
        cout <<"3.Thoat"<<endl;
        cout <<"chon: "; 
        cin >> chon;
        if (chon == 3){
            // Thoát chương trình
            cout << "SEE YOU AGAIN" << endl;
            break;
        } else if (chon == 1){
            // Nếu đăng nhập thành công thì vào hệ thống quản lý sân
            if (dn.login()){
                ListSportField man; // Đối tượng quản lý danh sách các sân thể thao
                int option;
        while(1){
            cout << endl;
            // Menu quản lý sân thể thao sau khi đăng nhập thành công
            cout <<"\tQUAN LY CAC SAN THE THAO"<<endl;
            cout << endl;
            cout <<"--------------------MENU---------------------"<<endl;
            cout <<"1.Nhap cac san gom: Bong Da, Bong Chuyen, Tenis, Pickleball, Badminton"<<endl;
            cout <<"2.Hien thi thong tin cac san"<<endl;
            cout <<"3.Hien thi thong tin san bong da"<<endl;
            cout <<"4.Hien thi thong tin san bong chuyen"<<endl;
            cout <<"5.Hien thi thong tin san tennis"<<endl;
            cout <<"6.Hien thi thong tin san pickleball"<<endl;
            cout <<"7.Hien thi thong tin san badminton"<<endl;
            cout <<"8.Add them 1 san bong da"<<endl;
            cout <<"9.Add them 1 san bong chuyen"<<endl;
            cout <<"10.Add them 1 san Tenis"<<endl;
            cout <<"11.Add them 1 san pickleball"<<endl;
            cout <<"12.Add them 1 san badminton"<<endl;
            cout <<"13.Xoa 1 san theo ID"<<endl;
            cout <<"14.Sap xep cac san theo chat luong (Tot -> Trung binh)"<<endl;
            cout <<"15.Sap xep cac san theo gia thue"<<endl;
            cout <<"16.Tim san theo chat luong (Tot or Trung binh)"<<endl;
            cout <<"17.Tim san theo gia"<<endl;
            cout <<"18.Dat san theo ID"<<endl;
            cout <<"19.Huy san theo ID"<<endl;
            cout <<"20.Ghi file danh sach san vao file listSportField.txt"<<endl;
            cout <<"21.Doc file listSportField.txt ra man hinh"<<endl;
            cout <<"22.Thoat"<<endl;
            cout <<"CHON: "; 
            cin >> option;
            // Thoát khỏi phần quản lý sân
            if (option == 22){
                cout <<"SEE YOU AGAIN !!"<<endl;
                break;
            } else if (option == 1){
                man.input(); // Nhập danh sách các sân
            } else if (option == 2){
                man.output(); // Hiển thị tất cả sân
            } else if (option == 3){
                man.outputFootball(); // Hiển thị sân bóng đá
            } else if (option == 4){
                man.outputVolleyball(); // Hiển thị sân bóng chuyền
            } else if (option == 5){
                man.outputTenis();  // Hiển thị sân tennis
            } else if (option == 6){
                man.outputPickleball(); // Hiển thị sân pickleball
            } else if (option == 7){
                man.outputBadminton();  // Hiển thị sân cầu lông
            } else if (option == 8){
                man.addFieldFootball();  // Thêm sân bóng đá
            } else if (option == 9){
                man.addFieldVolleyball();  // Thêm sân bóng chuyền
            } else if (option == 10){
                man.addFieldTenis();  // Thêm sân tennis
            } else if (option == 11){
                man.addFieldPickleball();  // Thêm sân pickleball
            } else if (option == 12){
                man.addFieldBadminton();  // Thêm sân cầu lông
            } else if (option == 13){
                 // Xóa sân theo ID
                string id;
                cin.ignore();
                cout <<"Nhap ID san ban muon xoa: "; 
                getline(cin,id);
                for (int i = 0;i < id.length();i++){
                    id[i] = tolower(id[i]);
                }
                man.removeFieldByID(id); 
            } else if (option == 14){
                man.sortByQuality();  // Sắp xếp theo chất lượng
            } else if (option == 15){
                man.sortByPrice();   // Sắp xếp theo giá thuê
            } else if (option == 16){
                 // Tìm sân theo chất lượng
                string chatluong; 
                cin.ignore();
                cout <<"Nhap chat luong ban muon tim: "<<endl;
                cout <<"- Tot"<<endl;
                cout <<"- Trung binh"<<endl;
                cout <<"Moi nhap: "; 
                getline(cin,chatluong);
                for (int i = 0;i < chatluong.length();i++){
                    chatluong[i] = tolower(chatluong[i]);
                }
                man.findFieldByQuality(chatluong);
            } else if (option == 17){
                // Tìm sân theo giá thuê
                double gia;
                cout <<"==================BANG GIA=================="<<endl;
                cout <<"San bong da: 220000, 200000, 180000, 170000"<<endl;
                cout <<"San bong chuyen: 150000, 130000, 100000, 90000"<<endl;
                cout <<"San tenis: 150000, 130000, 100000, 90000"<<endl;
                cout <<"San pickleball: 180000, 150000, 110000, 80000"<<endl;
                cout <<"San cau long: 350000, 300000, 280000, 240000, 220000, 170000, 140000, 110000"<<endl;
                cout <<"Moi ban nhap gia: "; 
                cin >> gia;
                man.findFieldByPrice(gia);
            } else if (option == 18){
                // Đặt sân theo ID
                string id;
                int gio;
                cin.ignore();
                cout <<"Nhap ID san muon dat: "; 
                getline(cin,id);
                for (int i = 0;i < id.length();i++){
                    id[i] = tolower(id[i]);
                }
                cout <<"Nhap so gio: "; 
                cin >> gio;
                man.datSanTheoID(id,gio);
            } else if (option == 19){
                // Hủy sân theo ID
                string id;
                cin.ignore();
                cout <<"Nhap ID san ma ban muon huy: "; 
                getline(cin,id);
                for (int i = 0;i < id.length();i++){
                    id[i] = tolower(id[i]);
                }
                man.huySanTheoID(id);
            } else if (option == 20){
                man.saveFile();
            } else if (option == 21){
                man.readFile();
            }
        }
            } else {
                cout <<"Dang nhap khong thanh cong !!" << endl;
            }
        } else if (chon == 2){
            dn.registerAccount(); // Đăng ký tài khoản mới
        }
     }
    return 0;
  }