#include "ClapTrap.hpp"
#include <iostream>
#include <string>

// 속성이 private이라 값을 직접 볼 수 없으므로,
// "[expect]" 줄에 적은 기대 동작과 바로 아래의 실제 출력을 비교한다.

static void title(const std::string &text)
{
    std::cout << std::endl << "===== " << text << " =====" << std::endl;
}

static void expect(const std::string &text)
{
    std::cout << "[expect] " << text << std::endl;
}

static void testConstructors(void)
{
    title("constructors / destructor");

    ClapTrap first("First");
    ClapTrap second;
    {
        expect("a copy of 'First' is made and destroyed inside this block");
        ClapTrap copy(first);
    }
    {
        expect("'Temp' is assigned from 'First' and destroyed at block end");
        ClapTrap temp("Temp");
        temp = first;
    }
    expect("destroyed in reverse order: 'Default', then 'First'");
}

static void testActions(void)
{
    title("attack / takeDamage / beRepaired");

    ClapTrap robot("Worker");

    robot.attack("dummy");
    robot.takeDamage(5);
    robot.beRepaired(3);
}

static void testNoEnergy(void)
{
    title("energy: 10 points");

    ClapTrap robot("Tired");

    expect("1 repair and 9 attacks use all the energy");
    robot.beRepaired(1);
    for (int i = 0; i < 9; i++)
        robot.attack("dummy");
    expect("attack and repair are refused, damage is still taken");
    robot.attack("dummy");
    robot.beRepaired(1);
    robot.takeDamage(1);
}

static void testNoHitPoints(void)
{
    title("hit points: 10");

    ClapTrap robot("Broken");

    expect("damage bigger than hit points: stops at 0");
    robot.takeDamage(100);
    expect("attack and repair are refused");
    robot.attack("dummy");
    robot.beRepaired(1);
}

int main(void)
{
    testConstructors();
    testActions();
    testNoEnergy();
    testNoHitPoints();
    return 0;
}
