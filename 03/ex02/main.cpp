#include "FragTrap.hpp"
#include <iostream>
#include <string>

// 속성이 protected라 값을 직접 볼 수 없으므로,
// "[expect]" 줄에 적은 기대 동작과 바로 아래의 실제 출력을 비교한다.

static void title(const std::string &text)
{
    std::cout << std::endl << "===== " << text << " =====" << std::endl;
}

static void expect(const std::string &text)
{
    std::cout << "[expect] " << text << std::endl;
}

// 반복 출력은 숨긴다 (cout이 실패 상태인 동안에는 출력이 무시된다)
static void attackQuietly(FragTrap &robot, int times)
{
    std::cout.setstate(std::ios::failbit);
    for (int i = 0; i < times; i++)
        robot.attack("dummy");
    std::cout.clear();
}

static void testConstructors(void)
{
    title("construction / destruction chaining");

    expect("ClapTrap is constructed first, then FragTrap");
    FragTrap first("First");
    FragTrap second;
    {
        expect("a copy of 'First' is made and destroyed inside this block");
        FragTrap copy(first);
    }
    {
        expect("'Temp' is assigned from 'First' and destroyed at block end");
        FragTrap temp("Temp");
        temp = first;
    }
    expect("reverse order: 'Default', then 'First' (FragTrap before ClapTrap)");
}

static void testActions(void)
{
    title("attack / takeDamage / beRepaired / highFivesGuys");

    FragTrap robot("Worker");

    expect("attack is inherited from ClapTrap, with 30 damage");
    robot.attack("dummy");
    robot.takeDamage(30);
    robot.beRepaired(10);
    robot.highFivesGuys();
}

static void testNoEnergy(void)
{
    title("energy: 100 points");

    FragTrap robot("Tired");

    expect("99 attacks (hidden), then the 100th succeeds");
    attackQuietly(robot, 99);
    robot.attack("dummy");
    expect("the 101st attack is refused");
    robot.attack("dummy");
}

static void testNoHitPoints(void)
{
    title("hit points: 100");

    FragTrap robot("Broken");

    expect("99 damage leaves 1 hit point: can still attack");
    robot.takeDamage(99);
    robot.attack("dummy");
    expect("1 more damage: attack is refused");
    robot.takeDamage(1);
    robot.attack("dummy");
}

int main(void)
{
    testConstructors();
    testActions();
    testNoEnergy();
    testNoHitPoints();
    return 0;
}
