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

static void attackTimes(ClapTrap &robot, int times)
{
    for (int i = 0; i < times; i++)
        robot.attack("dummy");
}

static void testConstructors(void)
{
    title("constructors / destructor");

    expect("default, name, copy constructor messages");
    ClapTrap nameless;
    ClapTrap named("Named");
    ClapTrap copy(named);

    expect("copy assignment message, then 'Named' attacks");
    nameless = named;
    nameless.attack("dummy");

    expect("self assignment keeps the object usable");
    ClapTrap &alias = named;
    named = alias;
    named.attack("dummy");

    expect("three destructor messages, in reverse order");
}

static void testEnergy(void)
{
    title("energy: 10 points");

    ClapTrap robot("Energy");

    expect("10 attacks succeed");
    attackTimes(robot, 10);
    expect("11th attack and repair are refused");
    robot.attack("dummy");
    robot.beRepaired(5);
    expect("damage can still be taken without energy");
    robot.takeDamage(1);
}

static void testRepairCostsEnergy(void)
{
    title("repair also costs energy");

    ClapTrap robot("Repairer");

    expect("5 repairs and 5 attacks succeed");
    for (int i = 0; i < 5; i++)
        robot.beRepaired(1);
    attackTimes(robot, 5);
    expect("no energy left: refused");
    robot.beRepaired(1);
}

static void testTakeDamageIsFree(void)
{
    title("takeDamage costs no energy");

    ClapTrap robot("Tank");

    expect("20 hits of 0 damage");
    for (int i = 0; i < 20; i++)
        robot.takeDamage(0);
    expect("all 10 attacks still succeed");
    attackTimes(robot, 10);
}

static void testHitPoints(void)
{
    title("hit points: 10, repair adds to them");

    ClapTrap robot("Health");

    expect("9 damage leaves 1 hit point: can still attack");
    robot.takeDamage(9);
    robot.attack("dummy");
    expect("repair 5, then 5 damage leaves 1: can still attack");
    robot.beRepaired(5);
    robot.takeDamage(5);
    robot.attack("dummy");
    expect("1 more damage: dead, attack and repair are refused");
    robot.takeDamage(1);
    robot.attack("dummy");
    robot.beRepaired(100);
}

static void testHugeDamage(void)
{
    title("damage bigger than hit points");

    ClapTrap robot("Overkill");

    expect("hit points stop at 0 (no wrap around): refused");
    robot.takeDamage(4294967295u);
    robot.attack("dummy");
    robot.beRepaired(1);
    expect("more damage on a dead robot is harmless");
    robot.takeDamage(1);
    robot.attack("dummy");
}

static void testCopyKeepsState(void)
{
    title("copy keeps the state");

    ClapTrap dead("Broken");
    dead.takeDamage(10);

    expect("the copy is dead too: refused");
    ClapTrap copy(dead);
    copy.attack("dummy");

    expect("assigned robot becomes dead too: refused");
    ClapTrap other("Fresh");
    other = dead;
    other.attack("dummy");
}

int main(void)
{
    testConstructors();
    testEnergy();
    testRepairCostsEnergy();
    testTakeDamageIsFree();
    testHitPoints();
    testHugeDamage();
    testCopyKeepsState();
    return 0;
}
