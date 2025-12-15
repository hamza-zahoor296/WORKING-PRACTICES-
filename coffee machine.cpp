#include<iostream>
#include<string>
#include<map>
using namespace std;

//resources check
bool resources_check(map<string, float>& resources, map<string,map<string, float> >& menu, string option){
	if(resources["water"] < menu[option]["water"] || resources["milk"] < menu[option]["milk"] || resources["coffee"] < menu[option]["coffee"]){return false;}
	else{return true;}
}

int main(){

//menu data
map<string,map<string, float> > menu;
//espresso recipe + cost
menu["espresso"]["water"]=50;
menu["espresso"]["milk"]=0;
menu["espresso"]["coffee"]=18;
menu["espresso"]["cost"]=1.5;
//latte recipe + cost 
menu["latte"]["water"]=200;
menu["latte"]["milk"]=150;
menu["latte"]["coffee"]=24;
menu["latte"]["cost"]=2.5;
//cappuccino recipe + cost
menu["cappuccino"]["water"]=250;
menu["cappuccino"]["milk"]=100;
menu["cappuccino"]["coffee"]=24;
menu["cappuccino"]["cost"]=3.0;

//resouces data
map<string, float> resources;
resources["water"]=300;
resources["milk"]=200;
resources["coffee"]=100;
resources["money"]=0;

//main control data
string control;
float change;
bool proceed;
int coins[4];
//main body
while (true){
	int options=0;
	
cout<<"What would you like to have \n";
if( resources_check(resources, menu, "espresso") ){cout<<"espresso : $1.5 \n";options+=1;}
if( resources_check(resources, menu, "latte") ){cout<<"latte : $2.5 \n";options+=1;}
if( resources_check(resources, menu, "cappuccino") ){cout<<"cappuccino : $3.0 \n";options+=1;}
//machine out of resources
if (options==0){cout<<endl<<"Sorry machine out of resources nothing available."; break;}
cout<<"Place your order: ";cin>>control;
cout<<"\n========================================================================================================================\n";
if(control=="off"){
cout<<"Turning off.......";
break;
}
else if(control=="report"){
cout<<"\tWater left "<<resources["water"]<<"ml \n\tMilk left "<<resources["milk"]<<"ml \n\tCoffee left "<<resources["coffee"]<<"g\n\tTotal money collected: $"<<resources["money"];
cout<<"\n\n========================================================================================================================\n";
continue;
}
else if(control=="espresso" || control=="latte" || control=="cappuccino"){
	map<string, float> recipe=menu[control];
	
	//coin reciever
	cout<<"Quarter(0.25): "; cin>>coins[0];
	cout<<"Dimes(0.10): "; cin>>coins[1];
	cout<<"Nickel(0.05): "; cin>>coins[2];
	cout<<"Pennies(0.01): "; cin>>coins[3];
	float total=coins[0]*0.25+coins[1]*0.10+coins[2]*0.05+coins[3]*0.01;
	
	//payment check & coffee make
	if ( total>=menu[control]["cost"] ){
	change=total-recipe["cost"];
	resources["water"]-=recipe["water"];
	resources["milk"]-=recipe["milk"];
	resources["coffee"]-=recipe["coffee"];		
	resources["money"]+=recipe["cost"];
	//change check
	if (change != 0){cout<<"\nHere's your change $"<<change<<endl;}
	cout<<"\nEnjoy your "<<control;
	}
	else{
	cout<<"\nInsufficient balance.\nCashback in progress...........\nHere's your money $"<<total;	
	}
		
}
else{
	cout<<"Wrong option";
}
cout<<"\n\n========================================================================================================================\n";
}

}
