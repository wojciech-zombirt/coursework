# --- EXERCISE 1 ---

class Stack:
    def __init__(self, max_size, dtype):
        self.max_size = max_size
        self.dtype = dtype
        self.items = [None] * max_size
        self.top_index = -1

    def push(self, item):
        self.top_index = self.top_index + 1
        self.items[self.top_index] = self.dtype(item)

    def pop(self):
        item = self.items[self.top_index]
        self.top_index = self.top_index - 1
        return item

    def isempty(self):
        return self.top_index == -1

    def top(self):
        return self.items[self.top_index]


def get_priority(op):
    # Reversed priority: + and - happen before * and /
    if op == '+' or op == '-': return 2
    if op == '*' or op == '/': return 1
    return 0


def convert_to_postfix(expression):
    stack = Stack(100, str)
    result = ""
    tokens = expression.split(" ")

    for token in tokens:
        if token == '+' or token == '-' or token == '*' or token == '/':
            while stack.isempty() == False and stack.top() != '(' and get_priority(stack.top()) >= get_priority(token):
                result = result + stack.pop() + " "
            stack.push(token)
        elif token == '(':
            stack.push(token)
        elif token == ')':
            while stack.top() != '(':
                result = result + stack.pop() + " "
            stack.pop()  # remove the '('
        else:
            result = result + token + " "

    while stack.isempty() == False:
        result = result + stack.pop() + " "

    return result


def calculate(expression):
    stack = Stack(100, float)
    tokens = expression.split(" ")

    for token in tokens:
        if token == "":
            continue

        if token == '+':
            b = stack.pop()
            a = stack.pop()
            stack.push(a + b)
        elif token == '-':
            b = stack.pop()
            a = stack.pop()
            stack.push(a - b)
        elif token == '*':
            b = stack.pop()
            a = stack.pop()
            stack.push(a * b)
        elif token == '/':
            b = stack.pop()
            a = stack.pop()
            stack.push(a / b)
        else:
            stack.push(float(token))

    return stack.pop()


print("--- Exercise 1 ---")
ex1 = convert_to_postfix("( 3 * 6 + 2 ) + ( 14 / 3 + 4 )")
print("Result 1:", calculate(ex1))

ex2 = convert_to_postfix("17 * ( 2 + 3 ) + 4 + ( 8 * 5 )")
print("Result 2:", calculate(ex2))


# --- EXERCISE 2 ---

class Node:
    def __init__(self, data):
        self.data = data
        self.next = None


class LinkedList:
    def __init__(self):
        self.head = None

    def insert(self, data):
        new_node = Node(data)
        if self.head == None:
            self.head = new_node
        else:
            current = self.head
            while current.next != None:
                current = current.next
            current.next = new_node


def check_palindrome(text):
    my_list = LinkedList()
    for letter in text:
        my_list.insert(letter)

    my_stack = Stack(100, str)

    # 1. Put everything into the stack
    current = my_list.head
    while current != None:
        my_stack.push(current.data)
        current = current.next

    # 2. Compare list with stack (stack pops in reverse order)
    current = my_list.head
    while current != None:
        if current.data != my_stack.pop():
            return False
        current = current.next

    return True


print("\n--- Exercise 2 ---")
print("12203022 is palindrome?", check_palindrome("12203022"))
print("3120213 is palindrome?", check_palindrome("3120213"))