// ConsoleApplicationtakım.cpp : Bu dosya 'main' işlevi içeriyor. Program yürütme orada başlayıp biter.
//

#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <ctime>

using namespace std;
//Sınıf tanımlama
class Team {
private:
	string name;
	float stars;
public:
	Team(string n, float s) {
		name = n;
	    setStars(s);
	}
	string getName() {
		return name;
	}
	float getStars() {
		return stars;
	}
	void setStars(float s) {
		while (s < 0.0 || s>5.0 || fmod(s, 0.5) != 0.0) { //0.5 katı olmasını kontrolü için fmod fonksiyonunu kullandım
			cout << "Lütfen geçerli bir değer giriniz";
			cin >> s;
		}
		stars = s;

	}
	void printInfo() {
		cout << "Team: " << name << " | Stars: " << stars << endl;
	}

};
string formatName(string name) {// takım adını düzeltmemize yarayan fonksiyon
	if (name.empty()) {
		return name;
	}
	name[0] = toupper(name[0]);
	for (int i = 1; i < name.length(); i++) {
		if (name[i - 1] == ' ')
			name[i] = toupper(name[i]);
		else name[i] = tolower(name[i]);
	}
	return name;
}
int main()
{
	srand(time(0));
	vector<Team>teams;
	teams.reserve(100);
	teams.emplace_back("Real Madrid", 5.0);
	teams.emplace_back("Galatasaray", 4.0);
	teams.emplace_back("Ajax", 4.5);
	teams.emplace_back("Manchester City", 5.0);
	teams.emplace_back("Bayern München", 4.5);
	teams.emplace_back("Liverpool", 4.5);
	teams.emplace_back("Arsenal", 4.5);
	teams.emplace_back("Barcelona", 4.5);
	teams.emplace_back("Paris Saint-Germain", 4.5);
	teams.emplace_back("Chelsea", 4.0);
	teams.emplace_back("Juventus", 4.0);
	teams.emplace_back("Manchester United", 4.0);
	teams.emplace_back("Inter Milan", 4.0);
	teams.emplace_back("Atlético Madrid", 4.0);
	teams.emplace_back("Tottenham Hotspur", 3.5);
	teams.emplace_back("AC Milan", 3.5);
	teams.emplace_back("RB Leipzig", 3.5);
	teams.emplace_back("Napoli", 3.5);
	teams.emplace_back("Bayer Leverkusen", 3.5);
	teams.emplace_back("Roma", 3.0);
	teams.emplace_back("Newcastle United", 3.0);
	while (true)
	{
		cout << "\n......MENU.....\n";
		cout << "1. Tüm takımları listele" << endl;
		cout << "2. Takım yıldızını değiştir" << endl;
		cout << "3. yıldız aralığına göre filtrele" << endl;
		cout << "4. Takım ekle" << endl;
		cout << "5. Takım silme" << endl;
		cout << "6. Takım arama" << endl;
		cout << "7.Rastgele Takım Seçici" << endl;
		cout << "8. Çıkış" << endl;
		int sec;
		cout << "Seçiminizi yapınız:";
		cin >> sec;

		switch (sec) {
		case 1: 
		{
			for (int i = 0; i < teams.size(); i++) {
				teams[i].printInfo();
			}
			break;
		}
		case 2:
		{
			int secim;
			for (int i = 0; i < teams.size(); i++) {
				cout << i + 1 << ".";
				teams[i].printInfo();
			}
			cout << "\n\nGüncellemek istediğiniz takımın numarasını giriniz:" << endl;
			cin >> secim;
			if (secim<1 || secim>teams.size()) {
				cout << "Lütfen geçerli bir sayı giriniz:" << endl;
			}
			else {
				float yeniYildiz;
				cout << "Yeni yıldız değerini giriniz" << endl;
				cin >> yeniYildiz;
				teams[secim - 1].setStars(yeniYildiz);
			}
			for (int i = 0; i < teams.size(); i++) {
				cout << i + 1 << ".";
				teams[i].printInfo();
			}
			break;
		}
		case 3: 
		{
			float max_yildiz, min_yildiz;
			cout << "Minimum yıldız değerini giriniz: ";
			cin >> min_yildiz; 
			cout << "\nMaximum yıldız değerini giriniz: ";
			cin >> max_yildiz;
			if (min_yildiz > max_yildiz) {
				swap(min_yildiz, max_yildiz);// Eğer değerler ters girilmişse swap ile değiştirilir
				cout << "Maksimum ve minimum değerler değiştirldi" << endl;
			}
			for (int i = 0; i < teams.size(); i++) {
				if (teams[i].getStars() <= max_yildiz && teams[i].getStars() >= min_yildiz) {
					teams[i].printInfo();
				}
			}
			break;
		}
		case 4: 
		{
			string yeni_takim;
			float yeni_yildiz;
			cin.ignore();
			cout << "Yeni takım adını giriniz:";
			getline(cin, yeni_takim);
			yeni_takim = formatName(yeni_takim);
			cout << "Yıldız değerini giriniz:";
			cin >> yeni_yildiz;
			teams.emplace_back(yeni_takim, yeni_yildiz);
			break;
		}
		case 5: {
			string silinen_takım;
			bool bulundu = false;
			cout << "Lütfen silmek istediğiniz takımın ismini giriniz:";
			cin.ignore();
			getline(cin, silinen_takım);
			for (int i = 0; i < teams.size(); i++) {
				if (teams[i].getName() == formatName(silinen_takım)) {
					teams.erase(teams.begin() + i);
					cout << "Takım başarıyla silindi" << endl;
					bulundu = true;
					break;
				}
			}
			if (bulundu == false) {
				cout << "Eşleşen takım bulunamadı" << endl;
			}
		break;
		}
		case 6: 
		{
			string aranan_takim;
			bool bulundu2 = false;
			cout << "Lütfen aramak istediğiniz takımın adını giriniz:";
			cin.ignore();
			getline(cin, aranan_takim);
			for (int i = 0; i < teams.size(); i++) {
				if (teams[i].getName() == formatName(aranan_takim)) {
					teams[i].printInfo();
					bulundu2 = true;
					break;
				}
			}
			if (bulundu2 == false) {
				cout << "Eşleşen takım bulunamadı" << endl;
			}
			break;
		}
		case 7: {
			int p0_1, p1_3, p3_4, p4_5;
			cout << "0-1 yıldızlı takımlar için lütfen yüzde giriniz:" << endl;
			cin >> p0_1;
			cout << "1-3 yıldızlı takımlar için lütfen yüzde giriniz:" << endl;
			cin >> p1_3;
			cout << "3-4 yıldızlı takımlar için lütfen yüzde giriniz:" << endl;
			cin >> p3_4;
			cout << "4-5 yıldızlı takımlar için lütfen yüzde giriniz:" << endl;
			cin >> p4_5;
			 
			if (p0_1 + p1_3 + p3_4 + p4_5 != 100) {
				cout << "Lütfen yüzdelerin toplamlarını 100 olacak şekilde ayarlayınız" << endl;
				break;
			}
			int r = rand() % 100+1;
			int aralikkod;
			if (r < p0_1)
				aralikkod = 1;
			else if (r < p0_1 + p1_3)
				aralikkod = 2;
			else if (r < p0_1 + p1_3 + p3_4)
				aralikkod = 3;
			else
				aralikkod = 4;

			float minstars, maxstars;
			switch (aralikkod) {
			case 1:
				minstars = 0.0; maxstars = 0.5;
				break;
			case 2: 
				minstars = 1.0; maxstars = 2.5;
				break;
			case 3:
				minstars = 3.0; maxstars = 3.5;
				break;
			case 4:
				minstars = 4.0; maxstars = 5.0;
				break;
			}
			vector<Team> adaylar;
			for (auto& t : teams) {
				float s = t.getStars();
				if (s >= minstars && s <= maxstars) {
					adaylar.push_back(t);
				}
			}

			if (adaylar.size() > 0) {
				int index = rand() % adaylar.size();
				cout << "Seçilen takım: " << adaylar[index].getName() << endl;
				cout << "Yıldız Değeri: " << adaylar[index].getStars() << endl;
			}
			else {
				cout << "Bu aralıkta takım bulunamadı" << endl;
			}
			break;
		}
		case 8:
		{
			cout << "Çıkış yapılıyor......" << endl;
			return 0;
			break;
		}
		default:
			cout << "Lütfen geçerli bir değer seçiniz..!" << endl;
		}
	}

}

// Programı çalıştır: Ctrl + F5 veya Hata Ayıkla > Hata Ayıklamadan Başlat menüsü
// Programda hata ayıkla: F5 veya Hata Ayıkla > Hata Ayıklamayı Başlat menüsü

// Kullanmaya Başlama İpuçları: 
//   1. Dosyaları eklemek/yönetmek için Çözüm Gezgini penceresini kullanın
//   2. Kaynak denetimine bağlanmak için Takım Gezgini penceresini kullanın
//   3. Derleme çıktısını ve diğer iletileri görmek için Çıktı penceresini kullanın
//   4. Hataları görüntülemek için Hata Listesi penceresini kullanın
//   5. Yeni kod dosyaları oluşturmak için Projeye Git > Yeni Öğe ekle veya varolan kod dosyalarını projeye eklemek için Proje > Var Olan Öğeyi Ekle adımlarını izleyin
//   6. Bu projeyi daha sonra yeniden açmak için Dosya > Aç > Proje'ye gidip .sln uzantılı dosyayı seçin
