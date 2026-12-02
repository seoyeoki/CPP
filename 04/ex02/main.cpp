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

// 조건이 참이면 [OK], 아니면 [KO]를 출력하고 실패 개수를 센다
static void check(const std::string &name, bool ok)
{
    if (!ok)
        g_failed++;
    std::cout << (ok ? "[OK] " : "[KO] ") << name << std::endl;
}

static void testArray(void)
{
    title("Animal array: half Dog, half Cat");

    // Animal animal;            // 주석을 풀면 컴파일 에러 (Animal은 추상 클래스)
    // Animal *p = new Animal(); // 이것도 컴파일 에러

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

        check("copy constructor: same idea 0", copy.getIdea(0) == "chase cats");
        check("copy constructor: same idea 99", copy.getIdea(99) == "last idea");

        original.setIdea(0, "changed");
        check("original changed, copy keeps its own idea", copy.getIdea(0) == "chase cats");

        copy.setIdea(1, "copy only");
        check("copy changed, original is not affected", original.getIdea(1) == "");
    }
    check("copy destroyed, original brain is still intact", original.getIdea(0) == "changed");

    Dog a;
    Dog b;
    a.setIdea(0, "idea of a");
    b.setIdea(0, "idea of b");

    b = a;
    check("assignment: b has the idea of a", b.getIdea(0) == "idea of a");

    a.setIdea(0, "a changed");
    check("a changed after assignment, b is not affected", b.getIdea(0) == "idea of a");

    Dog &alias = b;
    b = alias;
    check("self assignment keeps the idea", b.getIdea(0) == "idea of a");
}

static void testCat(void)
{
    title("Cat: deep copy");

    Cat original;
    original.setIdea(0, "sleep all day");
    original.setIdea(99, "last idea");

    {
        Cat copy(original);

        check("copy constructor: same idea 0", copy.getIdea(0) == "sleep all day");
        check("copy constructor: same idea 99", copy.getIdea(99) == "last idea");

        original.setIdea(0, "changed");
        check("original changed, copy keeps its own idea", copy.getIdea(0) == "sleep all day");

        copy.setIdea(1, "copy only");
        check("copy changed, original is not affected", original.getIdea(1) == "");
    }
    check("copy destroyed, original brain is still intact", original.getIdea(0) == "changed");

    Cat a;
    Cat b;
    a.setIdea(0, "idea of a");
    b.setIdea(0, "idea of b");

    b = a;
    check("assignment: b has the idea of a", b.getIdea(0) == "idea of a");

    a.setIdea(0, "a changed");
    check("a changed after assignment, b is not affected", b.getIdea(0) == "idea of a");

    Cat &alias = b;
    b = alias;
    check("self assignment keeps the idea", b.getIdea(0) == "idea of a");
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
