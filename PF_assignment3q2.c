/*A space research organization is developing a simulation to track the fuel levels of a
spacecraft as it travels between multiple planets. During its journey, the spacecraft consumes a fixed
amount of fuel at each planetary stop due to thrust and atmospheric entry. However, when it passes
through certain gravitational zones, it regenerates some fuel because of gravitational assists that
reduce energy usage. Additionally, after every fourth planetary stop, the spacecraft undergoes a
“solar recharge,” where its solar panels absorb extra energy from nearby stars, increasing its fuel
reserves. The mission control team wants to model this behavior using a recursive function
calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets) that
prints the remaining fuel after each planet in the format "Planet X: Fuel Remaining = Y", and
determines whether the spacecraft can complete its journey. The base case occurs when either the
fuel is exhausted or all planets have been visited, and the recursive case handles fuel adjustments for
each subsequent planet.*/
#include<stdio.h>
void calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets);
int main(){
	int startingFuel = 500;
	int fuelConsumption = 80;
	int recharge = 30;
	int solarBonus = 120;
	int planet = 1;
	int totalPlanets = 12;
	calculateFuel(startingFuel, fuelConsumption, recharge, solarBonus, planet, totalPlanets);
}
void calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets){
	if(planet>totalPlanets){
		printf("All the planets have been visited");
		return;
	}
	else if(fuel<=0){
		printf("The fuel has been exhausted");
		return;
	}
	else{
		fuel-=consumption;      //consumes a fixed amount of consumption at every stop
		fuel+=recharge;          //fuel because of gravitational assists
		if(planet%4==0){
			fuel+=solarBonus;     //solar recharge for eveery 4th planetary stop
		}
		if(fuel<=0){
			fuel = 0; 		
		}
		
        printf("Planet %d: Fuel Remaining = %d\n", planet, fuel);  //print fuel status
        calculateFuel(fuel, consumption, recharge, solarBonus, planet + 1, totalPlanets);
    }
}
 
