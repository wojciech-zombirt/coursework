
from laboratory1A import Stack

class ListElement:
    def __init__(self, data):
        self.data = data # pojedynczy znak
        self.next = None # nastepny element

class LinkedList:
    def __init__(self):
        self.head = None

    def insert_string(self, text):
        for char in text:
            new_element = ListElement(char)

            #brak heada - wstawiamy jako pierszy
            if self.head == None:
                self.head = new_element
            else:
                # Szukamy ogona listy
                current = self.head
                while current.next != None:
                    current = current.next

                current.next = new_element

def check_palindrome(text):
    #Robimy nową listę z naszego słowa
    my_list = LinkedList()
    my_list.insert_string(text)

    my_stack = Stack(100, "string")

    # Przechodzimy przez listę i ładujemy wszystko na staka
    current = my_list.head
    while current != None:
        my_stack.push(current.data)
        current = current.next


    current = my_list.head #poczatek listy od lewej do prawej


    while current != None:
        # Zdejmujemy znak ze staku (daje slowo od tylu)
        stack_char = my_stack.pop()

        if current.data != stack_char:
            return False  #przod nie rowny tyl nie palindrom

        current = current.next

    #koniec petli brak roznic = palindrom
    return True




string1 = "12203022"
print("Checking:", string1)
if check_palindrome(string1) == True:
    print("Result: Palindrome")
else:
    print("Result: NOT Palindrome")

string2 = "3120213"
print("Checking:", string2)
if check_palindrome(string2) == True:
    print("Result: Palindrome")
else:
    print("Result: NOT Palindrome")

string3 = "kajak"
print("Checking:", string3)
if check_palindrome(string3) == True:
    print("Result: Palindrome")
else:
    print("Result: NOT Palindrome")