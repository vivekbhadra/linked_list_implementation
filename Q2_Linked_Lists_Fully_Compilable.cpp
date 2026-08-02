#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>

using namespace std;

template<typename T>
struct ListNode
{
    T item;
    ListNode<T>* pPrevNode;
    ListNode<T>* pNextNode;

    explicit ListNode(const T& value)
        : item(value), pPrevNode(nullptr), pNextNode(nullptr)
    {
    }
};

template<typename T>
class List
{
  public:
    List() = default;

    List(const List<T>& other)
    {
        copyFrom(other);
    }

    List(List<T>&& other) noexcept
        : pFirstNode(other.pFirstNode),
          pLastNode(other.pLastNode),
          pCurrentNode(other.pCurrentNode),
          listSize(other.listSize)
    {
        other.pFirstNode = nullptr;
        other.pLastNode = nullptr;
        other.pCurrentNode = nullptr;
        other.listSize = 0;
    }

    List<T>& operator=(List<T> other)
    {
        swap(*this, other);
        return *this;
    }

    ~List()
    {
        clear();
    }

    friend void swap(List<T>& first, List<T>& second) noexcept
    {
        using std::swap;
        swap(first.pFirstNode, second.pFirstNode);
        swap(first.pLastNode, second.pLastNode);
        swap(first.pCurrentNode, second.pCurrentNode);
        swap(first.listSize, second.listSize);
    }

    void insert_front(const T& item)
    {
        auto* node = new ListNode<T>(item);
        node->pNextNode = pFirstNode;

        if (pFirstNode != nullptr)
            pFirstNode->pPrevNode = node;
        else
            pLastNode = node;

        pFirstNode = node;
        ++listSize;
    }

    void insert_end(const T& item)
    {
        auto* node = new ListNode<T>(item);
        node->pPrevNode = pLastNode;

        if (pLastNode != nullptr)
            pLastNode->pNextNode = node;
        else
            pFirstNode = node;

        pLastNode = node;
        ++listSize;
    }

    void insert(int p, const T& item)
    {
        if (p < 0 || p > listSize)
            throw out_of_range("insert position is outside the list");

        if (p == 0)
        {
            insert_front(item);
            return;
        }

        if (p == listSize)
        {
            insert_end(item);
            return;
        }

        ListNode<T>* next = nodeAt(p);
        ListNode<T>* previous = next->pPrevNode;
        auto* node = new ListNode<T>(item);
        node->pPrevNode = previous;
        node->pNextNode = next;
        previous->pNextNode = node;
        next->pPrevNode = node;
        ++listSize;
    }

    T remove_front()
    {
        return remove(0);
    }

    T remove_end()
    {
        if (listSize == 0)
            throw out_of_range("cannot remove from an empty list");
        return remove(listSize - 1);
    }

    T remove(int p)
    {
        ListNode<T>* node = nodeAt(p);
        T value = node->item;

        if (node->pPrevNode != nullptr)
            node->pPrevNode->pNextNode = node->pNextNode;
        else
            pFirstNode = node->pNextNode;

        if (node->pNextNode != nullptr)
            node->pNextNode->pPrevNode = node->pPrevNode;
        else
            pLastNode = node->pPrevNode;

        if (pCurrentNode == node)
            pCurrentNode = node->pNextNode;

        delete node;
        --listSize;
        return value;
    }

    T get(int p) const
    {
        return nodeAt(p)->item;
    }

    T get_next()
    {
        if (pCurrentNode == nullptr)
            throw out_of_range("list cursor is not on a node");

        T value = pCurrentNode->item;
        pCurrentNode = pCurrentNode->pNextNode;
        return value;
    }

    T get_prev()
    {
        if (pCurrentNode == nullptr)
            throw out_of_range("list cursor is not on a node");

        T value = pCurrentNode->item;
        pCurrentNode = pCurrentNode->pPrevNode;
        return value;
    }

    void setp(int p)
    {
        pCurrentNode = nodeAt(p);
    }

    void setp_first()
    {
        pCurrentNode = pFirstNode;
    }

    void setp_last()
    {
        pCurrentNode = pLastNode;
    }

    int size() const
    {
        return listSize;
    }

    void print()
    {
        pCurrentNode = pFirstNode;
        while (pCurrentNode != nullptr)
        {
            cout << pCurrentNode->item << " ";
            pCurrentNode = pCurrentNode->pNextNode;
        }
        cout << endl;
    }

    void reverse()
    {
        ListNode<T>* current = pFirstNode;
        ListNode<T>* temp = nullptr;

        while (current != nullptr)
        {
            temp = current->pPrevNode;
            current->pPrevNode = current->pNextNode;
            current->pNextNode = temp;
            current = current->pPrevNode;
        }

        temp = pFirstNode;
        pFirstNode = pLastNode;
        pLastNode = temp;
        pCurrentNode = pFirstNode;
    }

    void append(List<T>& L2)
    {
        L2.setp_first();
        for (int i = 0; i < L2.size(); ++i)
            insert_end(L2.get_next());
    }

    List<T> split(int p)
    {
        if (p < 0 || p > listSize)
            throw out_of_range("split position is outside the list");

        List<T> newList;
        const int originalSize = listSize;
        for (int i = p; i < originalSize; ++i)
            newList.insert_end(remove(p));
        return newList;
    }

    bool remove(int p1, int p2)
    {
        if (p1 < 0 || p2 >= listSize || p1 > p2)
            return false;

        const int numberToRemove = p2 - p1 + 1;
        for (int i = 0; i < numberToRemove; ++i)
            remove(p1);
        return true;
    }

    bool contains(const T& value)
    {
        pCurrentNode = pFirstNode;
        while (pCurrentNode != nullptr)
        {
            if (pCurrentNode->item == value)
                return true;
            pCurrentNode = pCurrentNode->pNextNode;
        }
        return false;
    }

    int occurrences(const T& value)
    {
        int count = 0;
        pCurrentNode = pFirstNode;
        while (pCurrentNode != nullptr)
        {
            if (pCurrentNode->item == value)
                ++count;
            pCurrentNode = pCurrentNode->pNextNode;
        }
        return count;
    }

    bool isSet()
    {
        pCurrentNode = pFirstNode;
        while (pCurrentNode != nullptr)
        {
            const T value = pCurrentNode->item;
            if (occurrences(value) > 1)
                return false;

            // occurrences() moves the cursor, so resume from the node after value.
            pCurrentNode = pFirstNode;
            while (pCurrentNode != nullptr && !(pCurrentNode->item == value))
                pCurrentNode = pCurrentNode->pNextNode;
            if (pCurrentNode != nullptr)
                pCurrentNode = pCurrentNode->pNextNode;
        }
        return true;
    }

    T sum()
    {
        T total = 0;
        pCurrentNode = pFirstNode;
        while (pCurrentNode != nullptr)
        {
            total += pCurrentNode->item;
            pCurrentNode = pCurrentNode->pNextNode;
        }
        return total;
    }

    T max()
    {
        ensureNotEmpty();
        pCurrentNode = pFirstNode;
        T maximum = pCurrentNode->item;
        while (pCurrentNode != nullptr)
        {
            if (pCurrentNode->item > maximum)
                maximum = pCurrentNode->item;
            pCurrentNode = pCurrentNode->pNextNode;
        }
        return maximum;
    }

    T min()
    {
        ensureNotEmpty();
        pCurrentNode = pFirstNode;
        T minimum = pCurrentNode->item;
        while (pCurrentNode != nullptr)
        {
            if (pCurrentNode->item < minimum)
                minimum = pCurrentNode->item;
            pCurrentNode = pCurrentNode->pNextNode;
        }
        return minimum;
    }

    double average()
    {
        ensureNotEmpty();
        return static_cast<double>(sum()) / listSize;
    }

    bool equals(List<T>& other)
    {
        if (listSize != other.size())
            return false;

        setp_first();
        other.setp_first();
        for (int i = 0; i < listSize; ++i)
        {
            if (get_next() != other.get_next())
                return false;
        }
        return true;
    }

    int indexOf(const T& value)
    {
        pCurrentNode = pFirstNode;
        for (int i = 0; i < listSize; ++i)
        {
            if (pCurrentNode->item == value)
                return i;
            pCurrentNode = pCurrentNode->pNextNode;
        }
        return -1;
    }

    void insertSorted(const T& item)
    {
        if (listSize == 0 || item <= get(0))
        {
            insert_front(item);
            return;
        }

        for (int i = 0; i < listSize; ++i)
        {
            if (get(i) > item)
            {
                insert(i, item);
                return;
            }
        }
        insert_end(item);
    }

    void removeDuplicates()
    {
        for (int i = 0; i < listSize; ++i)
        {
            const T value = get(i);
            for (int j = i + 1; j < listSize; ++j)
            {
                if (get(j) == value)
                {
                    remove(j);
                    --j;
                }
            }
        }
    }

    bool isEmpty() const
    {
        return listSize == 0;
    }

    bool isSorted()
    {
        if (listSize <= 1)
            return true;

        pCurrentNode = pFirstNode;
        while (pCurrentNode->pNextNode != nullptr)
        {
            if (pCurrentNode->item > pCurrentNode->pNextNode->item)
                return false;
            pCurrentNode = pCurrentNode->pNextNode;
        }
        return true;
    }

    void merge(List<T>& other)
    {
        other.setp_first();
        for (int i = 0; i < other.size(); ++i)
            insertSorted(other.get_next());
    }

    List<T> subList(int from, int to)
    {
        if (from < 0 || to < from)
            throw out_of_range("invalid subList range");

        List<T> result;
        for (int i = from; i <= to && i < listSize; ++i)
            result.insert_end(get(i));
        return result;
    }

    void sort()
    {
        if (listSize <= 1)
            return;

        bool sorted;
        do
        {
            sorted = true;
            pCurrentNode = pFirstNode;
            while (pCurrentNode->pNextNode != nullptr)
            {
                if (pCurrentNode->item > pCurrentNode->pNextNode->item)
                {
                    std::swap(pCurrentNode->item, pCurrentNode->pNextNode->item);
                    sorted = false;
                }
                pCurrentNode = pCurrentNode->pNextNode;
            }
        } while (!sorted);
    }

    List<T> intersection(List<T>& other)
    {
        List<T> result;
        pCurrentNode = pFirstNode;
        while (pCurrentNode != nullptr)
        {
            ListNode<T>* next = pCurrentNode->pNextNode;
            const T value = pCurrentNode->item;
            if (other.contains(value) && !result.contains(value))
                result.insert_end(value);
            pCurrentNode = next;
        }
        return result;
    }

    List<T> unionWith(List<T>& other)
    {
        List<T> result;
        pCurrentNode = pFirstNode;
        while (pCurrentNode != nullptr)
        {
            ListNode<T>* next = pCurrentNode->pNextNode;
            const T value = pCurrentNode->item;
            if (!result.contains(value))
                result.insert_end(value);
            pCurrentNode = next;
        }

        other.setp_first();
        for (int i = 0; i < other.size(); ++i)
        {
            const T value = other.get_next();
            if (!result.contains(value))
                result.insert_end(value);
        }
        return result;
    }

    List<T> difference(List<T>& other)
    {
        List<T> result;
        pCurrentNode = pFirstNode;
        while (pCurrentNode != nullptr)
        {
            ListNode<T>* next = pCurrentNode->pNextNode;
            const T value = pCurrentNode->item;
            if (!other.contains(value))
                result.insert_end(value);
            pCurrentNode = next;
        }
        return result;
    }

    void toArray(T* arr)
    {
        if (arr == nullptr && listSize != 0)
            throw invalid_argument("array pointer must not be null");

        pCurrentNode = pFirstNode;
        for (int i = 0; i < listSize; ++i)
        {
            arr[i] = pCurrentNode->item;
            pCurrentNode = pCurrentNode->pNextNode;
        }
    }

    void replaceAll(const T& oldVal, const T& newVal)
    {
        pCurrentNode = pFirstNode;
        while (pCurrentNode != nullptr)
        {
            if (pCurrentNode->item == oldVal)
                pCurrentNode->item = newVal;
            pCurrentNode = pCurrentNode->pNextNode;
        }
    }

    T getNthFromEnd(int n) const
    {
        if (n < 0 || n >= listSize)
            throw out_of_range("n is outside the list");
        return get(listSize - 1 - n);
    }

    int count(const T& value)
    {
        return occurrences(value);
    }

  private:
    ListNode<T>* pFirstNode = nullptr;
    ListNode<T>* pLastNode = nullptr;
    ListNode<T>* pCurrentNode = nullptr;
    int listSize = 0;

    ListNode<T>* nodeAt(int p) const
    {
        if (p < 0 || p >= listSize)
            throw out_of_range("list position is outside the list");

        if (p < listSize / 2)
        {
            ListNode<T>* node = pFirstNode;
            for (int i = 0; i < p; ++i)
                node = node->pNextNode;
            return node;
        }

        ListNode<T>* node = pLastNode;
        for (int i = listSize - 1; i > p; --i)
            node = node->pPrevNode;
        return node;
    }

    void ensureNotEmpty() const
    {
        if (listSize == 0)
            throw out_of_range("operation requires a non-empty list");
    }

    void clear() noexcept
    {
        ListNode<T>* node = pFirstNode;
        while (node != nullptr)
        {
            ListNode<T>* next = node->pNextNode;
            delete node;
            node = next;
        }

        pFirstNode = nullptr;
        pLastNode = nullptr;
        pCurrentNode = nullptr;
        listSize = 0;
    }

    void copyFrom(const List<T>& other)
    {
        for (ListNode<T>* node = other.pFirstNode;
             node != nullptr;
             node = node->pNextNode)
        {
            insert_end(node->item);
        }
    }
};

template<typename T>
int search_r(List<T>& lst, const T& key)
{
    int lastPos = -1;
    lst.setp_first();
    for (int i = 0; i < lst.size(); ++i)
    {
        if (lst.get_next() == key)
            lastPos = i;
    }
    return lastPos;
}

void run2024ResitQ2()
{
    cout << "2024 RESIT Q2\n";

    auto* list1 = new List<char>;
    list1->insert_end('C');
    list1->insert_end('B');
    list1->insert_end('A');

    auto* list2 = new List<char>;
    list2->insert_end('D');
    list2->insert_end('E');
    list2->insert_end('F');

    cout << "List1: ";
    list1->print();
    cout << "List2: ";
    list2->print();

    list1->reverse();
    cout << "Reverse: ";
    list1->print();

    list1->append(*list2);
    cout << "Append: ";
    list1->print();

    List<char> list3 = list1->split(2);
    cout << "List1: ";
    list1->print();
    cout << "List3: ";
    list3.print();

    list3.remove(0, 1);
    cout << "List3: ";
    list3.print();

    delete list1;
    delete list2;
}

void run2025ResitQ2()
{
    cout << "\n2025 RESIT Q2\n";

    auto* list1 = new List<int>;
    auto* list2 = new List<int>;

    for (int i = 1; i <= 5; ++i)
        list1->insert_end(i);
    for (int i = 3; i <= 7; ++i)
        list2->insert_end(i);

    cout << "list1: ";
    list1->print();
    cout << "list2: ";
    list2->print();

    if (list1->contains(2))
        cout << "list1 contains 2, ";
    if (!list2->contains(2))
        cout << "list2 does not contain 2" << endl;

    cout << "Value   list1   list2\n";
    cout << "~~~~~   ~~~~~   ~~~~~\n";
    for (int value = 1; value <= 7; ++value)
    {
        cout << value << "       " << list1->occurrences(value)
             << "       " << list2->occurrences(value) << '\n';
    }

    list2->insert_end(6);
    cout << "list1: ";
    list1->print();
    if (list1->isSet())
        cout << "is a set\n";

    cout << "list2: ";
    list2->print();
    if (!list2->isSet())
        cout << "is not a set\n";

    delete list1;
    delete list2;
}

void run2023ResitQ3()
{
    cout << "\n2023 RESIT Q3\n";

    List<int> list1;
    list1.insert_end(10);
    list1.insert_end(15);
    list1.insert_end(12);
    list1.insert_end(18);
    list1.insert_end(15);

    cout << "List1: ";
    list1.print();

    const int pos = search_r(list1, 15);
    if (pos != -1)
        cout << "Last occurrence of 15 at position: " << pos << endl;
    else
        cout << "15 not found." << endl;
}

int main()
{
    run2024ResitQ2();
    run2025ResitQ2();
    run2023ResitQ3();
    return 0;
}
