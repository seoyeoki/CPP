#include "ClapTrap.hpp"
#include "ScavTrap.hpp"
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

static void attackTimes(ScavTrap &robot, int times)
{
    for (int i = 0; i < times; i++)
        robot.attack("dummy");
}

static void testChaining(void)
{
    title("construction / destruction chaining");

    expect("ClapTrap is constructed first, then ScavTrap");
    ScavTrap robot("Chain");

    expect("ScavTrap is destroyed first, then ClapTrap");
}

static void testDifferentMessages(void)
{
    title("ClapTrap and ScavTrap");

    ClapTrap clap("Clap");
    ScavTrap scav("Scav");

    expect("ClapTrap attacks with 0 damage");
    clap.attack("dummy");
    expect("ScavTrap attacks with its own message and 20 damage");
    scav.attack("dummy");
    expect("inherited takeDamage and beRepaired work on ScavTrap");
    scav.takeDamage(30);
    scav.beRepaired(10);
}

static void testConstructors(void)
{
    title("constructors / assignment");

    expect("default, name, copy constructor chaining");
    ScavTrap nameless;
    ScavTrap named("Named");
    ScavTrap copy(named);

    expect("copy assignment message, then 'Named' attacks");
    nameless = named;
    nameless.attack("dummy");

    expect("self assignment keeps the object usable");
    ScavTrap &alias = named;
    named = alias;
    named.attack("dummy");

    expect("three robots destroyed in reverse order");
}

static void testEnergy(void)
{
    title("energy: 50 points");

    ScavTrap robot("Energy");

    expect("50 attacks succeed");
    attackTimes(robot, 50);
    expect("51st attack and repair are refused");
    robot.attack("dummy");
    robot.beRepaired(5);
    expect("guardGate and takeDamage still work without energy");
    robot.guardGate();
    robot.takeDamage(1);
}

static void testHitPoints(void)
{
    title("hit points: 100");

    ScavTrap robot("Health");

    expect("99 damage leaves 1 hit point: can still attack");
    robot.takeDamage(99);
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

static void testCopyKeepsState(void)
{
    title("copy keeps the state");

    ScavTrap weak("Weak");
    weak.takeDamage(99);

    ScavTrap copy(weak);
    ScavTrap assigned("Fresh");
    assigned = weak;

    expect("both have 1 hit point: 1 damage kills them, refused");
    copy.takeDamage(1);
    copy.attack("dummy");
    assigned.takeDamage(1);
    assigned.attack("dummy");
    expect("the original is still alive");
    weak.attack("dummy");

    ScavTrap tired("Tired");
    attackTimes(tired, 50);

    expect("the copy of a tired robot has no energy: refused");
    ScavTrap tiredCopy(tired);
    tiredCopy.attack("dummy");
}

int main(void)
{
    testChaining();
    testDifferentMessages();
    testConstructors();
    testEnergy();
    testHitPoints();
    testCopyKeepsState();
    return 0;
}
