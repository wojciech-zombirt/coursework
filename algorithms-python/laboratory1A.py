class Stack:
    def __init__(self, size, data_type):
        self.bucket = []  # nasza lista na elementy
        self.max_size = size
        self.data_type = data_type

    def isempty(self):
        if len(self.bucket) == 0:
            return True
        return False

    def push(self, element):
        if len(self.bucket) < self.max_size: #czy jest miejsce
            self.bucket.append(element)
        else:
            print("Stack is full")  # pelny stack

    def pop(self):
        if self.isempty() == True:
            return None
        return self.bucket.pop()  # zdejmujemy element z gory

    def top(self):
        if self.isempty() == True:
            return None
        return self.bucket[-1]  # tylko podgladamy gore bez zdejmowania


def get_priority(op):
    if op == '+' or op == '-':
        return 2
    if op == '*' or op == '/':
        return 1
    return 0


def to_postfix(text):
    s = Stack(100, "string")
    output = ""
    words = text.split(" ")

    for w in words:
        if w == '+' or w == '-' or w == '*' or w == '/':
            # zdejmujemy ze stacka jesli priorytet jest wiekszy/rowny
            while s.isempty() == False and s.top() != '(' and get_priority(s.top()) >= get_priority(w):
                output = output + s.pop() + " "
            s.push(w)
        elif w == '(':
            s.push(w)
        elif w == ')':
            # zdejmujemy wszystko az do nawiasu otwierajacego
            while s.top() != '(':
                output = output + s.pop() + " "
            s.pop()
        else:
            output = output + w + " "  # zwykla liczba idzie na wyjscie

    # zrzucamy reszte ze stosu na koniec
    while s.isempty() == False:
        output = output + s.pop() + " "
    return output


def eval_postfix(text):
    s = Stack(100, "float")
    words = text.split(" ")

    for w in words:
        if w == "":
            continue

        # jak trafiamy na operator, liczymy z dwoma liczbami
        if w == '+' or w == '-' or w == '*' or w == '/':
            right = s.pop()
            left = s.pop()

            if w == '+': s.push(left + right)
            if w == '-': s.push(left - right)
            if w == '*': s.push(left * right)
            if w == '/': s.push(left / right)
        else:
            s.push(float(w))  # liczbe po prostu wrzucamy na stacku

    return s.pop()  # sam wynik

if __name__ == '__main__':
    print("Equation 1: ( 3 * 6 + 2 ) + ( 14 / 3 + 4 )")
    postfix1 = to_postfix("( 3 * 6 + 2 ) + ( 14 / 3 + 4 )")
    print("Postfix:", postfix1)
    print("Result:", eval_postfix(postfix1))

    print("Equation 2: 17 * ( 2 + 3 ) + 4 + ( 8 * 5 )")
    postfix2 = to_postfix("17 * ( 2 + 3 ) + 4 + ( 8 * 5 )")
    print("Postfix:", postfix2)
    print("Result:", eval_postfix(postfix2))