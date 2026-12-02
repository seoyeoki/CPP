#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include <iostream>
#include <string>

static int g_failed = 0;

static void title(const std::string &text)
{
    std::cout << std::endl << "===== " << text << " =====" << std::endl;
}

// 기대 값과 실제 값을 함께 출력한다 (같으면 [OK], 다르면 [KO])
static void check(const std::string &name, const std::string &actual, const std::string &expected)
{
    bool ok = (actual == expected);

    if (!ok)
        g_failed++;
    std::cout << (ok ? "[OK] " : "[KO] ") << name
              << " : expected \"" << expected << "\", got \"" << actual << "\"" << std::endl;
}

static void testArray(void)
{
    title("Animal array: half Dog, half Cat");

    const int N = 6;
    Animal *animals[N];

    for (int i = 0; i < N; i++)
    {
        if (i < N / 2)
            animals[i] = new Dog();
        else
            animals[i] = new Cat();
    }

    for (int i = 0; i < N; i++)
        animals[i]->makeSound();

    // Animal *로 지워도 Dog/Cat -> Brain -> Animal 순서로 모두 소멸해야 한다
    for (int i = 0; i < N; i++)
        delete animals[i];
}

static void testDog(void)
{
    title("Dog: deep copy");

    Dog original;
    original.setIdea(0, "chase cats");
    original.setIdea(99, "last idea");

    {
        Dog copy(original);

        check("copy constructor: copy idea 0", copy.getIdea(0), "chase cats");
        check("copy constructor: copy idea 99", copy.getIdea(99), "last idea");

        original.setIdea(0, "changed");
        check("original idea 0 -> 'changed', copy idea 0", copy.getIdea(0), "chase cats");

        copy.setIdea(1, "copy only");
        check("copy idea 1 -> 'copy only', original idea 1", original.getIdea(1), "");
    }
    check("copy destroyed, original idea 0", original.getIdea(0), "changed");

    Dog assigned;
    assigned.setIdea(0, "idea before assignment");

    assigned = original;
    check("assignment assigned = original: assigned idea 0", assigned.getIdea(0), "changed");

    original.setIdea(0, "original changed again");
    check("original idea 0 -> 'original changed again', assigned idea 0", assigned.getIdea(0), "changed");

    Dog &alias = assigned;
    assigned = alias;
    check("self assignment assigned = assigned: idea 0", assigned.getIdea(0), "changed");
}

static void testCat(void)
{
    title("Cat: deep copy");

    Cat original;
    original.setIdea(0, "sleep all day");
    original.setIdea(99, "last idea");

    {
        Cat copy(original);

        check("copy constructor: copy idea 0", copy.getIdea(0), "sleep all day");
        check("copy constructor: copy idea 99", copy.getIdea(99), "last idea");

        original.setIdea(0, "changed");
        check("original idea 0 -> 'changed', copy idea 0", copy.getIdea(0), "sleep all day");

        copy.setIdea(1, "copy only");
        check("copy idea 1 -> 'copy only', original idea 1", original.getIdea(1), "");
    }
    check("copy destroyed, original idea 0", original.getIdea(0), "changed");

    Cat assigned;
    assigned.setIdea(0, "idea before assignment");

    assigned = original;
    check("assignment assigned = original: assigned idea 0", assigned.getIdea(0), "changed");

    original.setIdea(0, "original changed again");
    check("original idea 0 -> 'original changed again', assigned idea 0", assigned.getIdea(0), "changed");

    Cat &alias = assigned;
    assigned = alias;
    check("self assignment assigned = assigned: idea 0", assigned.getIdea(0), "changed");
}

int main(void)
{
    testArray();
    testDog();
    testCat();

    title("result");
    if (g_failed == 0)
        std::cout << "ALL OK" << std::endl;
    else
        std::cout << g_failed << " test(s) KO" << std::endl;

    return g_failed == 0 ? 0 : 1;
}
