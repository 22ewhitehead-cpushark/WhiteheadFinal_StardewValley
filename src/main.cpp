#include <iostream>
#include <sstream>
#include <fstream>
#include <string>

using namespace std;
class SeasonTotals{
    private:
        int monthlyTotalCrop, monthlyTotalLive;
    public:
        SeasonTotals(){
            monthlyTotalCrop = 0;
            monthlyTotalLive = 0;
        };
        SeasonTotals(int monthlyTotalCrop, int monthlyTotalLive){
            this -> monthlyTotalCrop = monthlyTotalCrop;
            this -> monthlyTotalLive = monthlyTotalLive;
        }
        void setNewMonthlyTotalCrop(int additionalTotal){
            monthlyTotalCrop += additionalTotal;
        }
        void setNewMonthlyTotalLive(int additionalTotal){
            monthlyTotalLive += additionalTotal;
        }
        string compare(){
            string highestT = "test";
            if (monthlyTotalCrop > monthlyTotalLive){
                highestT = "Crops";
            }
            else if(monthlyTotalCrop < monthlyTotalLive){
                highestT = "Livestock";
            }
            else{
                highestT = "neither";
            }
            return highestT;
        }
};

class Season{
    private:
        int year, totalCropRevenue, totalLivestockRevenue;
        string seasonName;
    public:
        Season(int year, string seasonName, int totalCropRevenue, int totalLivestockRevenue){
            this -> year = year;
            this -> seasonName = seasonName;
            this -> totalCropRevenue = totalCropRevenue;
            this -> totalLivestockRevenue = totalLivestockRevenue;
        };
        int getYear(){return year;}
        string getSeasonName(){return seasonName;}
        int getTotalCropRevenue(){return totalCropRevenue;}
        int getTotalLivestockRevenue(){return totalLivestockRevenue;}

};

void collectAndCompare() {
    ifstream fin("/Users/emilywhitehead/Documents/CS 1410 Spring 2026/WhiteheadFinal_StardewValley/files/stardew_dataset.csv");

    string season, yea, da, cropsSol, cropRevenu, livestockRevenu, expense, totalRevenu, netProfi;

    int currentYear = -1;
    string currentSeason = "";

    int totalCropRevenues = 0;
    int totalLivestockRevenues = 0;
    int totalTotalCropRevenues = 0;
    int totalTotalLivestockRevenues = 0;
    SeasonTotals spring;
    SeasonTotals summer;
    SeasonTotals winter;
    SeasonTotals fall;
    string highest;

    while (getline(fin, yea, ',')) {
        getline(fin, season, ',');
        getline(fin, da, ',');
        getline(fin, cropsSol, ',');
        getline(fin, cropRevenu, ',');
        getline(fin, livestockRevenu, ',');
        getline(fin, expense, ',');
        getline(fin, totalRevenu, ',');
        getline(fin, netProfi, '\n');

        int year = stoi(yea);
        int day = stoi(da);
        int cropRevenue = stoi(cropRevenu);
        int livestockRevenue = stoi(livestockRevenu);

        if (season != currentSeason || year != currentYear) {
            totalCropRevenues = 0;
            totalLivestockRevenues = 0;
            currentSeason = season;
            currentYear = year;
        }

        totalCropRevenues += cropRevenue;
        totalLivestockRevenues += livestockRevenue;
        totalTotalCropRevenues += cropRevenue;
        totalTotalLivestockRevenues += livestockRevenue;

        if (day == 28) {
            Season s(year, season, totalCropRevenues, totalLivestockRevenues);
            cout << "Year: " << s.getYear() << ", " << s.getSeasonName() << ", Total Crop Revenue: $" << s.getTotalCropRevenue() << ", Total Livestock Revenue: $" << s.getTotalLivestockRevenue() << endl;
            if (year == 1){
                if (season == "Spring"){
                    spring = SeasonTotals(totalCropRevenues, totalLivestockRevenues);
                }
                else if(season == "Summer"){
                    summer = SeasonTotals(totalCropRevenues, totalLivestockRevenues);
                }
                else if(season == "Winter"){
                    winter = SeasonTotals(totalCropRevenues, totalLivestockRevenues);
                }
                else if(season == "Fall"){
                    fall = SeasonTotals(totalCropRevenues, totalLivestockRevenues);
                }
            }
            else {
                if (season == "Spring"){
                    spring.setNewMonthlyTotalCrop(totalCropRevenues);
                    spring.setNewMonthlyTotalLive(totalLivestockRevenues);
                    highest = spring.compare();
                }
                else if(season == "Summer"){
                    summer.setNewMonthlyTotalCrop(totalCropRevenues);
                    summer.setNewMonthlyTotalLive(totalLivestockRevenues);
                    highest = summer.compare();
                }
                else if(season == "Winter"){
                    winter.setNewMonthlyTotalCrop(totalCropRevenues);
                    winter.setNewMonthlyTotalLive(totalLivestockRevenues);
                    highest = winter.compare();
                }
                else if(season == "Fall"){
                    fall.setNewMonthlyTotalCrop(totalCropRevenues);
                    fall.setNewMonthlyTotalLive(totalLivestockRevenues);
                    highest = fall.compare();
                }
                cout << "For " << season << " of both years, " << highest << " was more profitable, so focus on ";
                if (highest == "Crops"){
                    cout << "planting crops. \n";
                }
                else if (highest == "Livestock"){
                    cout << "taking care of animals. \n";
                }
                else{
                    cout << "either.\n";
                }
            }
        }
    }
    fin.close();
    cout << "Total Revenue of Crops: $" << totalTotalCropRevenues << endl;
    cout << "Total Revenue of Livestock: $" << totalTotalLivestockRevenues << endl;
}



int main(){
    collectAndCompare();

    return 0;
}