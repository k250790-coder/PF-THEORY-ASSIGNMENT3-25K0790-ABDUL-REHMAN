#include <stdio.h>

int calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets)
{
    if (fuel <= 0) {
        printf("Planet %d: Fuel Remaining = 0\n", planet);
        return 0;
    }

    if (planet > totalPlanets) {
        return fuel;
    }

    fuel = fuel - consumption;

    if (fuel < 0) fuel = 0;

    if (planet % 2 == 0) {
        fuel = fuel + recharge;
    }

    if (planet % 4 == 0) {
        fuel = fuel + solarBonus;
    }

    if (fuel < 0) fuel = 0;

    printf("Planet %d: Fuel Remaining = %d\n", planet, fuel);

    return calculateFuel(fuel, consumption, recharge, solarBonus, planet + 1, totalPlanets);
}

int main()
{
    int fuel, consumption, recharge, solarBonus, totalPlanets;

    printf("Enter initial fuel: ");
    scanf("%d", &fuel);

    printf("Enter fuel consumption per planet: ");
    scanf("%d", &consumption);

    printf("Enter recharge amount: ");
    scanf("%d", &recharge);

    printf("Enter solar bonus: ");
    scanf("%d", &solarBonus);

    printf("Enter total planets: ");
    scanf("%d", &totalPlanets);

    int finalFuel = calculateFuel(fuel, consumption, recharge, solarBonus, 1, totalPlanets);

    if (finalFuel <= 0)
        printf("\nSpacecraft could NOT complete the journey.\n");
    else
        printf("\nSpacecraft successfully completed the journey with %d fuel left.\n", finalFuel);

    return 0;
}
