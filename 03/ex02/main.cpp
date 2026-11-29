#include "ClapTrap.hpp"
#include "ScavTrap.hpp"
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

static void attackTimes(FragTrap &robot, int times)
{
    for (int i = 0; i < times; i++)
        robot.attack("dummy");
}

static void testChaining(void)
{
    title("construction / destruction chaining");

    expect("ClapTrap is constructed first, then FragTrap");
    FragTrap robot("Chain");

    expect("FragTrap is destroyed first, then ClapTrap");
}

static void testThreeRobots(void)
{
    title("ClapTrap, ScavTrap and FragTrap");

    ClapTrap clap("Clap");
    ScavTrap scav("Scav");
    FragTrap frag("Frag");

    expect("ClapTrap attacks with 0 damage");
    clap.attack("dummy");
    expect("ScavTrap attacks with its own message and 20 damage");
    scav.attack("dummy");
    expect("FragTrap uses the inherited ClapTrap attack with 30 damage");
    frag.attack("dummy");

    expect("each derived robot has its own special ability");
    scav.guardGate();
    frag.highFivesGuys();

    expect("inherited takeDamage and beRepaired work on FragTrap");
    frag.takeDamage(30);
    frag.beRepaired(10);
}

static void testConstructors(void)
{
    title("constructors / assignment");

    expect("default, name, copy constructor chaining");
    FragTrap nameless;
    FragTrap named("Named");
    FragTrap copy(named);

    expect("copy assignment message, then 'Named' attacks");
    nameless = named;
    nameless.attack("dummy");

    expect("self assignment keeps the object usable");
    FragTrap &alias = named;
    named = alias;
    named.attack("dummy");

    expect("three robots destroyed in reverse order");
}

static void testEnergy(void)
{
    title("energy: 100 points");

    FragTrap robot("Energy");

    expect("100 attacks succeed");
    attackTimes(robot, 100);
    expect("101st attack and repair are refused");
    robot.attack("dummy");
    robot.beRepaired(5);
    expect("highFivesGuys and takeDamage still work without energy");
    robot.highFivesGuys();
    robot.takeDamage(1);
}

static void testHitPoints(void)
{
    title("hit points: 100");

    FragTrap robot("Health");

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

    FragTrap weak("Weak");
    weak.takeDamage(99);

    FragTrap copy(weak);
    FragTrap assigned("Fresh");
    assigned = weak;

    expect("both have 1 hit point: 1 damage kills them, refused");
    copy.takeDamage(1);
    copy.attack("dummy");
    assigned.takeDamage(1);
    assigned.attack("dummy");
    expect("the original is still alive");
    weak.attack("dummy");

    FragTrap tired("Tired");
    attackTimes(tired, 100);

    expect("the copy of a tired robot has no energy: refused");
    FragTrap tiredCopy(tired);
    tiredCopy.attack("dummy");
}

int main(void)
{
    testChaining();
    testThreeRobots();
    testConstructors();
    testEnergy();
    testHitPoints();
    testCopyKeepsState();
    return 0;
}
