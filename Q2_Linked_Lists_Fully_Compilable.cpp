#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>

using namespace std;

template <typename T> struct ListNode
{
    T m_item;
    ListNode<T>* m_pPrevNode;
    ListNode<T>* m_pNextNode;

    explicit ListNode(const T& value)
        : m_item(value),
          m_pPrevNode(nullptr),
          m_pNextNode(nullptr)
    {
    }
};

template <typename T> class List
{
public:
    List() = default;

    List(const List<T>& other)
    {
        copyFrom(other);
    }

    List(List<T>&& other) noexcept
        : m_pFirstNode(other.m_pFirstNode),
          m_pLastNode(other.m_pLastNode),
          m_pCurrentNode(other.m_pCurrentNode),
          m_listSize(other.m_listSize)
    {
        other.m_pFirstNode = nullptr;
        other.m_pLastNode = nullptr;
        other.m_pCurrentNode = nullptr;
        other.m_listSize = 0;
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
        swap(first.m_pFirstNode, second.m_pFirstNode);
        swap(first.m_pLastNode, second.m_pLastNode);
        swap(first.m_pCurrentNode, second.m_pCurrentNode);
        swap(first.m_listSize, second.m_listSize);
    }

    void insert_front(const T& item)
    {
        auto* node = new ListNode<T>(item);
        node->m_pNextNode = m_pFirstNode;

        if (m_pFirstNode != nullptr)
            m_pFirstNode->m_pPrevNode = node;
        else
            m_pLastNode = node;

        m_pFirstNode = node;
        ++m_listSize;
    }

    void insert_end(const T& item)
    {
        auto* node = new ListNode<T>(item);
        node->m_pPrevNode = m_pLastNode;

        if (m_pLastNode != nullptr)
            m_pLastNode->m_pNextNode = node;
        else
            m_pFirstNode = node;

        m_pLastNode = node;
        ++m_listSize;
    }

    void insert(int p, const T& item)
    {
        if (p < 0 || p > m_listSize)
            throw out_of_range("insert position is outside the list");

        if (p == 0)
        {
            insert_front(item);
            return;
        }

        if (p == m_listSize)
        {
            insert_end(item);
            return;
        }

        ListNode<T>* next = nodeAt(p);
        ListNode<T>* previous = next->m_pPrevNode;
        auto* node = new ListNode<T>(item);
        node->m_pPrevNode = previous;
        node->m_pNextNode = next;
        previous->m_pNextNode = node;
        next->m_pPrevNode = node;
        ++m_listSize;
    }

    T remove_front()
    {
        return remove(0);
    }

    T remove_end()
    {
        if (m_listSize == 0)
            throw out_of_range("cannot remove from an empty list");
        return remove(m_listSize - 1);
    }

    T remove(int p)
    {
        ListNode<T>* node = nodeAt(p);
        T value = node->m_item;

        if (node->m_pPrevNode != nullptr)
            node->m_pPrevNode->m_pNextNode = node->m_pNextNode;
        else
            m_pFirstNode = node->m_pNextNode;

        if (node->m_pNextNode != nullptr)
            node->m_pNextNode->m_pPrevNode = node->m_pPrevNode;
        else
            m_pLastNode = node->m_pPrevNode;

        if (m_pCurrentNode == node)
            m_pCurrentNode = node->m_pNextNode;

        delete node;
        --m_listSize;
        return value;
    }

    T get(int p) const
    {
        return nodeAt(p)->m_item;
    }

    T get_next()
    {
        if (m_pCurrentNode == nullptr)
            throw out_of_range("list cursor is not on a node");

        T value = m_pCurrentNode->m_item;
        m_pCurrentNode = m_pCurrentNode->m_pNextNode;
        return value;
    }

    T get_prev()
    {
        if (m_pCurrentNode == nullptr)
            throw out_of_range("list cursor is not on a node");

        T value = m_pCurrentNode->m_item;
        m_pCurrentNode = m_pCurrentNode->m_pPrevNode;
        return value;
    }

    void setp(int p)
    {
        m_pCurrentNode = nodeAt(p);
    }

    void setp_first()
    {
        m_pCurrentNode = m_pFirstNode;
    }

    void setp_last()
    {
        m_pCurrentNode = m_pLastNode;
    }

    int size() const
    {
        return m_listSize;
    }

    void print()
    {
        m_pCurrentNode = m_pFirstNode;
        while (m_pCurrentNode != nullptr)
        {
            cout << m_pCurrentNode->m_item << " ";
            m_pCurrentNode = m_pCurrentNode->m_pNextNode;
        }
        cout << endl;
    }

    void reverse()
    {
        ListNode<T>* current = m_pFirstNode;
        ListNode<T>* temp = nullptr;

        while (current != nullptr)
        {
            temp = current->m_pPrevNode;
            current->m_pPrevNode = current->m_pNextNode;
            current->m_pNextNode = temp;
            current = current->m_pPrevNode;
        }

        temp = m_pFirstNode;
        m_pFirstNode = m_pLastNode;
        m_pLastNode = temp;
        m_pCurrentNode = m_pFirstNode;
    }

    void append(List<T>& L2)
    {
        L2.setp_first();
        for (int i = 0; i < L2.size(); ++i)
            insert_end(L2.get_next());
    }

    List<T> split(int p)
    {
        if (p < 0 || p > m_listSize)
            throw out_of_range("split position is outside the list");

        List<T> newList;
        const int originalSize = m_listSize;
        for (int i = p; i < originalSize; ++i)
            newList.insert_end(remove(p));
        return newList;
    }

    // Removes elements from position p1 to p2 (inclusive).
    // Returns true if successful, false otherwise.
    bool remove(int p1, int p2)
    {
        if (p1 < 0 || p2 >= m_listSize || p1 > p2)
            return false;

        const int numberToRemove = p2 - p1 + 1;
        for (int i = 0; i < numberToRemove; ++i)
            remove(p1);
        return true;
    }

    bool contains(const T& value)
    {
        m_pCurrentNode = m_pFirstNode;
        while (m_pCurrentNode != nullptr)
        {
            if (m_pCurrentNode->m_item == value)
                return true;
            m_pCurrentNode = m_pCurrentNode->m_pNextNode;
        }
        return false;
    }

    int occurrences(const T& value)
    {
        int count = 0;
        m_pCurrentNode = m_pFirstNode;
        while (m_pCurrentNode != nullptr)
        {
            if (m_pCurrentNode->m_item == value)
                ++count;
            m_pCurrentNode = m_pCurrentNode->m_pNextNode;
        }
        return count;
    }

    bool isSet()
    {
        m_pCurrentNode = m_pFirstNode;
        while (m_pCurrentNode != nullptr)
        {
            const T value = m_pCurrentNode->m_item;
            if (occurrences(value) > 1)
                return false;

            // occurrences() moves the cursor, so resume from the node after value.
            m_pCurrentNode = m_pFirstNode;
            while (m_pCurrentNode != nullptr && !(m_pCurrentNode->m_item == value))
                m_pCurrentNode = m_pCurrentNode->m_pNextNode;
            if (m_pCurrentNode != nullptr)
                m_pCurrentNode = m_pCurrentNode->m_pNextNode;
        }
        return true;
    }

    T sum()
    {
        T total = 0;
        m_pCurrentNode = m_pFirstNode;
        while (m_pCurrentNode != nullptr)
        {
            total += m_pCurrentNode->m_item;
            m_pCurrentNode = m_pCurrentNode->m_pNextNode;
        }
        return total;
    }

    T max()
    {
        ensureNotEmpty();
        m_pCurrentNode = m_pFirstNode;
        T maximum = m_pCurrentNode->m_item;
        while (m_pCurrentNode != nullptr)
        {
            if (m_pCurrentNode->m_item > maximum)
                maximum = m_pCurrentNode->m_item;
            m_pCurrentNode = m_pCurrentNode->m_pNextNode;
        }
        return maximum;
    }

    T min()
    {
        ensureNotEmpty();
        m_pCurrentNode = m_pFirstNode;
        T minimum = m_pCurrentNode->m_item;
        while (m_pCurrentNode != nullptr)
        {
            if (m_pCurrentNode->m_item < minimum)
                minimum = m_pCurrentNode->m_item;
            m_pCurrentNode = m_pCurrentNode->m_pNextNode;
        }
        return minimum;
    }

    double average()
    {
        ensureNotEmpty();
        return static_cast<double>(sum()) / m_listSize;
    }

    bool equals(List<T>& other)
    {
        if (m_listSize != other.size())
            return false;

        setp_first();
        other.setp_first();
        for (int i = 0; i < m_listSize; ++i)
        {
            if (get_next() != other.get_next())
                return false;
        }
        return true;
    }

    int indexOf(const T& value)
    {
        m_pCurrentNode = m_pFirstNode;
        for (int i = 0; i < m_listSize; ++i)
        {
            if (m_pCurrentNode->m_item == value)
                return i;
            m_pCurrentNode = m_pCurrentNode->m_pNextNode;
        }
        return -1;
    }

    void insertSorted(const T& item)
    {
        if (m_listSize == 0 || item <= get(0))
        {
            insert_front(item);
            return;
        }

        for (int i = 0; i < m_listSize; ++i)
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
        for (int i = 0; i < m_listSize; ++i)
        {
            const T value = get(i);
            for (int j = i + 1; j < m_listSize; ++j)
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
        return m_listSize == 0;
    }

    bool isSorted()
    {
        if (m_listSize <= 1)
            return true;

        m_pCurrentNode = m_pFirstNode;
        while (m_pCurrentNode->m_pNextNode != nullptr)
        {
            if (m_pCurrentNode->m_item > m_pCurrentNode->m_pNextNode->m_item)
                return false;
            m_pCurrentNode = m_pCurrentNode->m_pNextNode;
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
        for (int i = from; i <= to && i < m_listSize; ++i)
            result.insert_end(get(i));
        return result;
    }

    void sort()
    {
        if (m_listSize <= 1)
            return;

        bool sorted;
        do
        {
            sorted = true;
            m_pCurrentNode = m_pFirstNode;
            while (m_pCurrentNode->m_pNextNode != nullptr)
            {
                if (m_pCurrentNode->m_item > m_pCurrentNode->m_pNextNode->m_item)
                {
                    std::swap(m_pCurrentNode->m_item, m_pCurrentNode->m_pNextNode->m_item);
                    sorted = false;
                }
                m_pCurrentNode = m_pCurrentNode->m_pNextNode;
            }
        } while (!sorted);
    }

    List<T> intersection(List<T>& other)
    {
        List<T> result;
        m_pCurrentNode = m_pFirstNode;
        while (m_pCurrentNode != nullptr)
        {
            ListNode<T>* next = m_pCurrentNode->m_pNextNode;
            const T value = m_pCurrentNode->m_item;
            if (other.contains(value) && !result.contains(value))
                result.insert_end(value);
            m_pCurrentNode = next;
        }
        return result;
    }

    List<T> unionWith(List<T>& other)
    {
        List<T> result;
        m_pCurrentNode = m_pFirstNode;
        while (m_pCurrentNode != nullptr)
        {
            ListNode<T>* next = m_pCurrentNode->m_pNextNode;
            const T value = m_pCurrentNode->m_item;
            if (!result.contains(value))
                result.insert_end(value);
            m_pCurrentNode = next;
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
        m_pCurrentNode = m_pFirstNode;
        while (m_pCurrentNode != nullptr)
        {
            ListNode<T>* next = m_pCurrentNode->m_pNextNode;
            const T value = m_pCurrentNode->m_item;
            if (!other.contains(value))
                result.insert_end(value);
            m_pCurrentNode = next;
        }
        return result;
    }

    void toArray(T* arr)
    {
        if (arr == nullptr && m_listSize != 0)
            throw invalid_argument("array pointer must not be null");

        m_pCurrentNode = m_pFirstNode;
        for (int i = 0; i < m_listSize; ++i)
        {
            arr[i] = m_pCurrentNode->m_item;
            m_pCurrentNode = m_pCurrentNode->m_pNextNode;
        }
    }

    void replaceAll(const T& oldVal, const T& newVal)
    {
        m_pCurrentNode = m_pFirstNode;
        while (m_pCurrentNode != nullptr)
        {
            if (m_pCurrentNode->m_item == oldVal)
                m_pCurrentNode->m_item = newVal;
            m_pCurrentNode = m_pCurrentNode->m_pNextNode;
        }
    }

    T getNthFromEnd(int n) const
    {
        if (n < 0 || n >= m_listSize)
            throw out_of_range("n is outside the list");
        return get(m_listSize - 1 - n);
    }

    int count(const T& value)
    {
        return occurrences(value);
    }

private:
    ListNode<T>* m_pFirstNode = nullptr;
    ListNode<T>* m_pLastNode = nullptr;
    ListNode<T>* m_pCurrentNode = nullptr;
    int m_listSize = 0;

    ListNode<T>* nodeAt(int p) const
    {
        if (p < 0 || p >= m_listSize)
            throw out_of_range("list position is outside the list");

        if (p < m_listSize / 2)
        {
            ListNode<T>* node = m_pFirstNode;
            for (int i = 0; i < p; ++i)
                node = node->m_pNextNode;
            return node;
        }

        ListNode<T>* node = m_pLastNode;
        for (int i = m_listSize - 1; i > p; --i)
            node = node->m_pPrevNode;
        return node;
    }

    void ensureNotEmpty() const
    {
        if (m_listSize == 0)
            throw out_of_range("operation requires a non-empty list");
    }

    void clear() noexcept
    {
        ListNode<T>* node = m_pFirstNode;
        while (node != nullptr)
        {
            ListNode<T>* next = node->m_pNextNode;
            delete node;
            node = next;
        }

        m_pFirstNode = nullptr;
        m_pLastNode = nullptr;
        m_pCurrentNode = nullptr;
        m_listSize = 0;
    }

    void copyFrom(const List<T>& other)
    {
        for (ListNode<T>* node = other.m_pFirstNode; node != nullptr; node = node->m_pNextNode)
        {
            insert_end(node->m_item);
        }
    }
};

template <typename T> int search_r(List<T>& lst, const T& key)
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
        cout << value << "       " << list1->occurrences(value) << "       "
             << list2->occurrences(value) << '\n';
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

void runRemainingListFunctions()
{
    cout << "\nREMAINING LIST FUNCTIONS\n";

    // insert_front(), insert(), get(), setp(), setp_first(), setp_last(),
    // get_next(), get_prev(), size(), remove_front(), remove_end() and remove()
    List<int> basicList;
    cout << "Initially empty: " << boolalpha << basicList.isEmpty() << '\n';

    basicList.insert_front(20);
    basicList.insert_front(10);
    basicList.insert_end(40);
    basicList.insert(2, 30);
    cout << "After insertions: ";
    basicList.print();
    cout << "Value at position 2: " << basicList.get(2) << '\n';
    cout << "Size: " << basicList.size() << '\n';

    basicList.setp(1);
    cout << "get_next() from position 1: " << basicList.get_next() << '\n';
    basicList.setp_last();
    cout << "get_prev() from the last position: " << basicList.get_prev() << '\n';
    basicList.setp_first();
    cout << "get_next() from the first position: " << basicList.get_next() << '\n';

    cout << "remove_front(): " << basicList.remove_front() << '\n';
    cout << "remove_end(): " << basicList.remove_end() << '\n';
    cout << "remove(0): " << basicList.remove(0) << '\n';
    cout << "Remaining list: ";
    basicList.print();

    // sum(), min(), max(), average(), indexOf(), count(), isSorted(), sort()
    // and removeDuplicates()
    List<int> values;
    values.insert_end(4);
    values.insert_end(2);
    values.insert_end(8);
    values.insert_end(2);

    cout << "\nValues: ";
    values.print();
    cout << "Sum: " << values.sum() << '\n';
    cout << "Minimum: " << values.min() << '\n';
    cout << "Maximum: " << values.max() << '\n';
    cout << "Average: " << values.average() << '\n';
    cout << "Index of 8: " << values.indexOf(8) << '\n';
    cout << "Count of 2: " << values.count(2) << '\n';
    cout << "Sorted before sort(): " << values.isSorted() << '\n';

    values.sort();
    cout << "After sort(): ";
    values.print();
    cout << "Sorted after sort(): " << values.isSorted() << '\n';

    values.removeDuplicates();
    cout << "After removeDuplicates(): ";
    values.print();

    // Copy constructor, move constructor, copy assignment, move assignment
    // and equals()
    List<int> copiedValues(values);
    cout << "Copy equals original: " << copiedValues.equals(values) << '\n';

    List<int> movedValues(std::move(copiedValues));
    cout << "Copied list empty after move: " << copiedValues.isEmpty() << '\n';
    cout << "Move-constructed list: ";
    movedValues.print();

    List<int> copyAssignedValues;
    copyAssignedValues = movedValues;
    cout << "Copy-assigned list: ";
    copyAssignedValues.print();

    List<int> moveAssignedValues;
    moveAssignedValues = std::move(movedValues);
    cout << "Move-assigned list: ";
    moveAssignedValues.print();

    // insertSorted(), merge() and subList()
    List<int> sortedValues;
    sortedValues.insert_end(1);
    sortedValues.insert_end(3);
    sortedValues.insertSorted(2);

    List<int> valuesToMerge;
    valuesToMerge.insert_end(0);
    valuesToMerge.insert_end(4);
    sortedValues.merge(valuesToMerge);
    cout << "\nAfter insertSorted() and merge(): ";
    sortedValues.print();

    List<int> selectedValues = sortedValues.subList(1, 3);
    cout << "subList(1, 3): ";
    selectedValues.print();

    // intersection(), unionWith() and difference()
    List<int> firstSet;
    firstSet.insert_end(1);
    firstSet.insert_end(2);
    firstSet.insert_end(3);
    firstSet.insert_end(4);

    List<int> secondSet;
    secondSet.insert_end(3);
    secondSet.insert_end(4);
    secondSet.insert_end(5);

    List<int> commonValues = firstSet.intersection(secondSet);
    List<int> combinedValues = firstSet.unionWith(secondSet);
    List<int> uniqueToFirst = firstSet.difference(secondSet);

    cout << "\nIntersection: ";
    commonValues.print();
    cout << "Union: ";
    combinedValues.print();
    cout << "Difference: ";
    uniqueToFirst.print();

    // toArray(), replaceAll() and getNthFromEnd()
    List<int> finalValues;
    finalValues.insert_end(10);
    finalValues.insert_end(20);
    finalValues.insert_end(20);
    finalValues.insert_end(30);
    finalValues.replaceAll(20, 25);

    cout << "\nAfter replaceAll(20, 25): ";
    finalValues.print();
    cout << "Element one position from the end: " << finalValues.getNthFromEnd(1) << '\n';

    auto* array = new int[finalValues.size()];
    finalValues.toArray(array);
    cout << "Array: ";
    for (int i = 0; i < finalValues.size(); ++i)
        cout << array[i] << ' ';
    cout << '\n';
    delete[] array;
}

int main()
{
    run2024ResitQ2();
    run2025ResitQ2();
    run2023ResitQ3();
    runRemainingListFunctions();
    return 0;
}