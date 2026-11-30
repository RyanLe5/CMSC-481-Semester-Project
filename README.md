# CMSC-481-Semester-Project

Created By: Ryan Le

UMBD ID: XA84294

## Credits
Usage of nlohmann's json parser: https://github.com/nlohmann/json

Usage of matthereagan's Webster's English Dictionary json file: https://github.com/matthewreagan/WebstersEnglishDictionary

## Project Description
This project includes implementations for a client, a single process server, and two multi-process servers.
server1.cpp is the single process server while server2.cpp and server3.cpp are both multi-process servers.
When clients connect to the server, they are allowed to enter any word, of which the server will look up its
dictionary definition and return it to the client.

## Important Information
There are provided precompiled .exe files for all servers. client.cpp, server1.cpp, and server3.cpp are 
compiled on Windows while server2.cpp is compiled on Linux since it uses the fork() command, which is 
not present in Windows. client.exe server1.exe and server3.exe must be ran on a Windows command prompt 
while server2.exe must be ran on a Linux terminal. Windows Subsystem for Linux is recommended to run server2.exe.

Each piece of code is compiled using the following commands (ensure that your computer has the g++ compiler):

In Windows command prompt:
```
g++ -Wall client.cpp -o client.exe -lws2_32
g++ -Wall server1.cpp -o server1.exe -lws2_32
g++ -Wall server3.cpp -o server3.exe -lws2_32
```

In Linux terminal:
```
g++ -Wall server2.cpp -o server2.exe
```

## Test Cases and Output
### 1. Connecting to server1.exe using client.exe and sending valid and invalid word
Server Output:
```
server1.exe 10230
Connected with client
Client sent message: twelve
Sending reply: One more that eleven; two and ten; twice six; a dozen. Twelve- men's morris. See the Note under Morris. -- Twelve Tables. (Rom. Antiq.) See under Table.

1. The number next following eleven; the sum of ten and two, or of twice six; twelve units or objects; a dozen. 2. A symbol representing twelve units, as 12, or xii. The Twelve (Script.), the twelve apostles. Matt. xxvi. 20.
Client sent message: wefwf
Sending reply: Word is not in dictionary.
```
Client Output:
```
client.exe 127.0.0.1 10230
Connected to server
Please enter the word that you need defined: twelve
Server replied: One more that eleven; two and ten; twice six; a dozen. Twelve- men's morris. See the Note under Morris. -- Twelve Tables. (Rom. Antiq.) See under Table.

1. The number next following eleven; the sum of ten and two, or of twice six; twelve units or objects; a dozen. 2. A symbol representing twelve units, as 12, or xii. The Twelve (Script.), the twelve apostles. Matt. xxvi. 20.
Please enter the word that you need defined: wefwf
Server replied: Word is not in dictionary.
Please enter the word that you need defined:
```

### 2. Connecting to server1.exe using client.exe while server is busy with another client
Client Output:
```
client.exe 127.0.0.1 10230
attemptConnection() failed: -1
```

### 3. client disconnects from server1.exe and another client connects
Server Output:
```
server1.exe 10230
Connected with client socket 308
Client sent message: twelve
Sending reply: One more that eleven; two and ten; twice six; a dozen. Twelve- men's morris. See the Note under Morris. -- Twelve Tables. (Rom. Antiq.) See under Table.

1. The number next following eleven; the sum of ten and two, or of twice six; twelve units or objects; a dozen. 2. A symbol representing twelve units, as 12, or xii. The Twelve (Script.), the twelve apostles. Matt. xxvi. 20.
Client sent message:
Sending reply: Word is not in dictionary.
Client socket 308 disconnected
Connected with client socket 308
Client sent message: two
Sending reply: One and one; twice one. "Two great lights." Gen. i. 16. "Two black clouds." Milton. Note: Two is often joined with other words, forming compounds signifying divided into, consisting of, or having, two parts, divisions, organs, or the like; as two-bladed, two-celled, two-eared, two-flowered, twohand, two-headed, two-horse, two-leafed or two- leaved, two-legged, two-lobed, two-masted, two-named, two-part, two- petaled, two-pronged, two-seeded, two-sided, two-story, two-stringed, two-foothed, two-valved, two-winged, and the like. One or two, a phrase often used indefinitely for a small number.

1. The sum of one; the number next greater than one, and next less than three; two units or objects. 2. A symbol representing two units, as 2, II., or ii. In two, asunder; into parts; in halves; in twain; as, cut in two.
Client sent message:
Sending reply: Word is not in dictionary.
Client socket 308 disconnected
```

Client 1 Output:
```
client.exe 127.0.0.1 10230
Connected to server
Please enter the word that you need defined: twelve
Server replied: One more that eleven; two and ten; twice six; a dozen. Twelve- men's morris. See the Note under Morris. -- Twelve Tables. (Rom. Antiq.) See under Table.

1. The number next following eleven; the sum of ten and two, or of twice six; twelve units or objects; a dozen. 2. A symbol representing twelve units, as 12, or xii. The Twelve (Script.), the twelve apostles. Matt. xxvi. 20.
Please enter the word that you need defined: wefwf
Server replied: Word is not in dictionary.
Please enter the word that you need defined: ^C
C:\Users\rando\OneDrive\Desktop\CMSC-481-Semester-Project>client.exe 127.0.0.1 10230
Connected to server
Please enter the word that you need defined: twelve
Server replied: One more that eleven; two and ten; twice six; a dozen. Twelve- men's morris. See the Note under Morris. -- Twelve Tables. (Rom. Antiq.) See under Table.

1. The number next following eleven; the sum of ten and two, or of twice six; twelve units or objects; a dozen. 2. A symbol representing twelve units, as 12, or xii. The Twelve (Script.), the twelve apostles. Matt. xxvi. 20.
Please enter the word that you need defined: ^C

```

Client 2 Output:
```
client.exe 127.0.0.1 10230
Connected to server
Please enter the word that you need defined: two
Server replied: One and one; twice one. "Two great lights." Gen. i. 16. "Two black clouds." Milton. Note: Two is often joined with other words, forming compounds signifying divided into, consisting of, or having, two parts, divisions, organs, or the like; as two-bladed, two-celled, two-eared, two-flowered, twohand, two-headed, two-horse, two-leafed or two- leaved, two-legged, two-lobed, two-masted, two-named, two-part, two- petaled, two-pronged, two-seeded, two-sided, two-story, two-stringed, two-foothed, two-valved, two-winged, and the like. One or two, a phrase often used indefinitely for a small number.

1. The sum of one; the number next greater than one, and next less than three; two units or objects. 2. A symbol representing two units, as 2, II., or ii. In two, asunder; into parts; in halves; in twain; as, cut in two.
Please enter the word that you need defined: send(^C
C:\Users\rando\OneDrive\Desktop\CMSC-481-Semester-Project>client.exe 127.0.0.1 10230
Connected to server
Please enter the word that you need defined: two
Server replied: One and one; twice one. "Two great lights." Gen. i. 16. "Two black clouds." Milton. Note: Two is often joined with other words, forming compounds signifying divided into, consisting of, or having, two parts, divisions, organs, or the like; as two-bladed, two-celled, two-eared, two-flowered, twohand, two-headed, two-horse, two-leafed or two- leaved, two-legged, two-lobed, two-masted, two-named, two-part, two- petaled, two-pronged, two-seeded, two-sided, two-story, two-stringed, two-foothed, two-valved, two-winged, and the like. One or two, a phrase often used indefinitely for a small number.

1. The sum of one; the number next greater than one, and next less than three; two units or objects. 2. A symbol representing two units, as 2, II., or ii. In two, asunder; into parts; in halves; in twain; as, cut in two.
Please enter the word that you need defined: ^C

```

### 3. Connecting to server2.exe using multiple clients, sending valid/invalid words, and disconnecting
Server Output:
```
./server2.exe 10230
Connected with client socket 4
Connected with client socket 5
Client socket 5 sent message: four
Sending reply: One more than three; twice two.

1. The sum of four units; four units or objects. 2. A symbol representing four units, as 4 or iv. 3. Four things of the same kind, esp. four horses; as, a chariot and four. All fours. See All fours, in the Vocabulary.
Client socket 5 sent message: wefjo
Sending reply: Word is not in dictionary.
Client socket 4 sent message: nie
Sending reply: Word is not in dictionary.
Client socket 4 sent message: ten
Sending reply: One more than nine; twice five. With twice ten sail I crossed the Phrygian Sea. Dryden. Note: Ten is often used, indefinitely, for several, many, and other like words. There 's proud modesty in merit, Averse from begging, and resolved to pay Ten times the gift it asks. Dryden.

1. The number greater by one than nine; the sum of five and five; ten units of objects. I will not destroy it for ten's sake. Gen. xviii. 32. 2. A symbol representing ten units, as 10, x, or X.
Client socket 4 sent message:
Sending reply: Word is not in dictionary.
Client socket 4 disconnected
Client socket 5 sent message: two
Sending reply: One and one; twice one. "Two great lights." Gen. i. 16. "Two black clouds." Milton. Note: Two is often joined with other words, forming compounds signifying divided into, consisting of, or having, two parts, divisions, organs, or the like; as two-bladed, two-celled, two-eared, two-flowered, twohand, two-headed, two-horse, two-leafed or two- leaved, two-legged, two-lobed, two-masted, two-named, two-part, two- petaled, two-pronged, two-seeded, two-sided, two-story, two-stringed, two-foothed, two-valved, two-winged, and the like. One or two, a phrase often used indefinitely for a small number.

1. The sum of one; the number next greater than one, and next less than three; two units or objects. 2. A symbol representing two units, as 2, II., or ii. In two, asunder; into parts; in halves; in twain; as, cut in two.
Client socket 5 sent message:
Sending reply: Word is not in dictionary.
Client socket 5 disconnected
```

Client 1 Output:
```
client.exe 127.0.0.1 10230
Connected to server
Please enter the word that you need defined: ten
Server replied: One more than nine; twice five. With twice ten sail I crossed the Phrygian Sea. Dryden. Note: Ten is often used, indefinitely, for several, many, and other like words. There 's proud modesty in merit, Averse from begging, and resolved to pay Ten times the gift it asks. Dryden.

1. The number greater by one than nine; the sum of five and five; ten units of objects. I will not destroy it for ten's sake. Gen. xviii. 32. 2. A symbol representing ten units, as 10, x, or X.
Please enter the word that you need defined: jfweiof
Server replied: Word is not in dictionary.
Please enter the word that you need defined: ^C
C:\Users\rando\OneDrive\Desktop\CMSC-481-Semester-Project>

C:\Users\rando\OneDrive\Desktop\CMSC-481-Semester-Project>client.exe 127.0.0.1 10230
Connected to server
Please enter the word that you need defined: nie
Server replied: Word is not in dictionary.
Please enter the word that you need defined: ten
Server replied: One more than nine; twice five. With twice ten sail I crossed the Phrygian Sea. Dryden. Note: Ten is often used, indefinitely, for several, many, and other like words. There 's proud modesty in merit, Averse from begging, and resolved to pay Ten times the gift it asks. Dryden.

1. The number greater by one than nine; the sum of five and five; ten units of objects. I will not destroy it for ten's sake. Gen. xviii. 32. 2. A symbol representing ten units, as 10, x, or X.
Please enter the word that you need defined: Se^C
```

Client 2 Output:
```
client.exe 127.0.0.1 10230
Connected to server
Please enter the word that you need defined: four
Server replied: One more than three; twice two.

1. The sum of four units; four units or objects. 2. A symbol representing four units, as 4 or iv. 3. Four things of the same kind, esp. four horses; as, a chariot and four. All fours. See All fours, in the Vocabulary.
Please enter the word that you need defined: wefjo
Server replied: Word is not in dictionary.
Please enter the word that you need defined: two
Server replied: One and one; twice one. "Two great lights." Gen. i. 16. "Two black clouds." Milton. Note: Two is often joined with other words, forming compounds signifying divided into, consisting of, or having, two parts, divisions, organs, or the like; as two-bladed, two-celled, two-eared, two-flowered, twohand, two-headed, two-horse, two-leafed or two- leaved, two-legged, two-lobed, two-masted, two-named, two-part, two- petaled, two-pronged, two-seeded, two-sided, two-story, two-stringed, two-foothed, two-valved, two-winged, and the like. One or two, a phrase often used indefinitely for a small number.

1. The sum of one; the number next greater than one, and next less than three; two units or objects. 2. A symbol representing two units, as 2, II., or ii. In two, asunder; into parts; in halves; in twain; as, cut in two.
Please enter the word that you need defined: ^C
```

### 4. Connecting to server3.exe with multiple clients, sending valid/invalid words, and disconnecting
Server Output:
```
server3.exe 10230
Connected with client socket number 316
Connected with client socket number 320
Client socket 316 sent message: fruit
Sending reply: 1. Whatever is produced for the nourishment or enjoyment of man or animals by the processes of vegetable growth, as corn, grass, cotton, flax, etc.; -- commonly used in the plural. Six years thou shalt sow thy land, and shalt gather in the fruits thereof. Ex. xxiii. 10. 2. (Hort.)  The pulpy, edible seed vessels of certain plants, especially those grown on branches above ground, as apples, oranges, grapes, melons, berries, etc. See 3. 3. (Bot.)  The ripened ovary of a flowering plant, with its contents and whatever parts are consolidated with it. Note: Fruits are classified as fleshy, drupaceous, and -dry. Fleshy fruits include berries, gourds, and melons, orangelike fruita and pomes; drupaceous fruits are stony within and fleshy without, as peaches, plums, and chercies;and dry fruits are further divided into achenes, follicles, legumes, capsules, nuts, and several other kinds. 4. (Bot.)  The spore cases or conceptacles of flowerless plants, as of ferns, mosses, algae, etc., with the spores contained in them. 6. The produce of animals; offspring; young; as, the fruit of the womb, of the loins, of the body. King Edward's fruit, true heir to the English crown. Shak. 6. That which is produced; the effect or consequence of any action; advantageous or desirable product or result; disadvantageous or evil consequence or effect; as, the fruits of labor, of self-denial, of intemperance. The fruit of rashness. Shak. What I obtained was the fruit of no bargain. Burke. They shall eat the fruit of their doings. Is. iii 10. The fruits of this education became visible. Macaulay. Note: Fruit is frequently used adjectively, signifying of, for, or pertaining to a fruit or fruits; as, fruit bud; fruit frame; fruit jar; fruit knife; fruit loft; fruit show; fruit stall; fruit tree; etc. Fruit bat (Zo├╢l.), one of the Frugivora; -- called also fruit- eating bat. -- Fruit bud (Bot.), a bud that produces fruit; -- in most oplants the same as the power bud. Fruit dot (Bot.), a collection of fruit cases, as in ferns. See Sorus. -- Fruit fly (Zo├╢l.), a small dipterous insect of the genus Drosophila, which lives in fruit, in the larval state. -- Fruit jar, a jar for holding preserved fruit, usually made of glass or earthenware. -- Fruit pigeon (Zo├╢l.), one of numerous species of pigeons of the family Carpophagid├ª, inhabiting India, Australia, and the Pacific Islands. They feed largely upon fruit. and are noted for their beautiful colors. -- Fruit sugar (Chem.), a kind of sugar occurring, naturally formed, in many ripe fruits, and in honey; levulose. The name is also, though rarely, applied to invert sugar, or to the natural mixture or dextrose and levulose resembling it, and found in fruits and honey. -- Fruit tree (Hort.), a tree cultivated for its edible fruit. -- Fruit worm (Zo├╢l.), one of numerous species of insect larv├ª: which live in the interior of fruit. They are mostly small species of Lepidoptera and Diptera. -- Small fruits (Hort.), currants, raspberries, strawberries, etc.

To bear fruit. Chesterfield.
Client socket 316 sent message: two
Sending reply: One and one; twice one. "Two great lights." Gen. i. 16. "Two black clouds." Milton. Note: Two is often joined with other words, forming compounds signifying divided into, consisting of, or having, two parts, divisions, organs, or the like; as two-bladed, two-celled, two-eared, two-flowered, twohand, two-headed, two-horse, two-leafed or two- leaved, two-legged, two-lobed, two-masted, two-named, two-part, two- petaled, two-pronged, two-seeded, two-sided, two-story, two-stringed, two-foothed, two-valved, two-winged, and the like. One or two, a phrase often used indefinitely for a small number.

1. The sum of one; the number next greater than one, and next less than three; two units or objects. 2. A symbol representing two units, as 2, II., or ii. In two, asunder; into parts; in halves; in twain; as, cut in two.
Client socket 320 sent message: three
Sending reply: One more than two; two and one. "I offer thee three things." 2 Sam. xxiv. 12. Three solemn aisles approach the shrine. Keble. Note: Three is often joined with other words, forming compounds signifying divided into, composed of, or containing, three parts, portions, organs, or the like; as, three-branched, three-capsuled, three-celled, three-cleft, three-edged, three-foot, three-footed, three-forked, three-grained, three-headed, three-legged, three- mouthed, three-nooked, three-petaled, three-pronged, three-ribbed, three-seeded, three-stringed, three-toed, and the like.

1. The number greater by a unit than two; three units or objects. 2. A symbol representing three units, as 3 or iii. Rule of three. (Arith.) See under Rule, n.
Client socket 320 sent message: vwerijweo
Sending reply: Word is not in dictionary.
Client socket 320 sent message:
Sending reply: Word is not in dictionary.
Client socket 320 disconnected
Client socket 316 sent message: nine
Sending reply: Eight and one more; one less than ten; as, nine miles. Nine men's morris. See Morris. -- Nine points circle (Geom.), a circle so related to any given triangle as to pass through the three points in which the perpendiculars from the angles of the triangle upon the opposite sides (or the sides produced) meet the sides. It also passes through the three middle points of the sides of the triangle and through the three middle points of those parts of the perpendiculars that are between their common point of meeting and the angles of the triangle. The circle is hence called the nine points or six points circle.

1. The number greater than eight by a unit; nine units or objects. 2. A symbol representing nine units, as 9 or ix. The Nine, the nine Muses.
Client socket 316 sent message:
Sending reply: Word is not in dictionary.
Client socket 316 disconnected
```

Client 1 Output:
```
client.exe 127.0.0.1 10230
Connected to server
Please enter the word that you need defined: fruit
Server replied: 1. Whatever is produced for the nourishment or enjoyment of man or animals by the processes of vegetable growth, as corn, grass, cotton, flax, etc.; -- commonly used in the plural. Six years thou shalt sow thy land, and shalt gather in the fruits thereof. Ex. xxiii. 10. 2. (Hort.)  The pulpy, edible seed vessels of certain plants, especially those grown on branches above ground, as apples, oranges, grapes, melons, berries, etc. See 3. 3. (Bot.)  The ripened ovary of a flowering plant, with its contents and whatever parts are consolidated with it. Note: Fruits are classified as fleshy, drupaceous, and -dry. Fleshy fruits include berries, gourds, and melons, orangelike fruita and pomes; drupaceous fruits are stony within and fleshy without, as peaches, plums, and chercies;and dry fruits are further divided into achenes, follicles, legumes, capsules, nuts, and several other kinds. 4. (Bot.)  The spore cases or conceptacles of flowerless plants, as of ferns, mosses, algae, etc., with the spores contained in them. 6. The produce of animals; offspring; young; as, the fruit of the womb, of the loins, of the body. King Edward's fruit, true heir to the English crown. Shak. 6. That which is produced; the effect or consequence of any action; advantageous or desirable product or result; disadvantageous or evil consequence or effect; as, the fruits of labor, of self-denial, of intemperance. The fruit of rashness. Shak. What I obtained was the fruit of no bargain. Burke. They shall eat the fruit of their doings. Is. iii 10. The fruits of this education became visible. Macaulay. Note: Fruit is frequently used adjectively, signifying of, for, or pertaining to a fruit or fruits; as, fruit bud; fruit frame; fruit jar; fruit knife; fruit loft; fruit show; fruit stall; fruit tree; etc. Fruit bat (Zo├╢l.), one of the Frugivora; -- called also fruit- eating bat. -- Fruit bud (Bot.), a bud that produces fruit; -- in most oplants the same as the power bud. Fruit dot (Bot.), a collection of fruit cases, as in ferns. See Sorus. -- Fruit fly (Zo├╢l.), a small dipterous insect of the genus Drosophila, which lives in fruit, in the larval state. -- Fruit jar, a jar for holding preserved fruit, usually made of glass or earthenware. -- Fruit pigeon (Zo├╢l.), one of numerous species of pigeons of the family Carpophagid├ª, inhabiting India, Australia, and the Pacific Islands. They feed largely upon fruit. and are noted for their beautiful colors. -- Fruit sugar (Chem.), a kind of sugar occurring, naturally formed, in many ripe fruits, and in honey; levulose. The name is also, though rarely, applied to invert sugar, or to the natural mixture or dextrose and levulose resembling it, and found in fruits and honey. -- Fruit tree (Hort.), a tree cultivated for its edible fruit. -- Fruit worm (Zo├╢l.), one of numerous species of insect larv├ª: which live in the interior of fruit. They are mostly small species of Lepidoptera and Diptera. -- Small fruits (Hort.), currants, raspberries, strawberries, etc.

To bear fruit. Chesterfield.
Please enter the word that you need defined: two
Server replied: One and one; twice one. "Two great lights." Gen. i. 16. "Two black clouds." Milton. Note: Two is often joined with other words, forming compounds signifying divided into, consisting of, or having, two parts, divisions, organs, or the like; as two-bladed, two-celled, two-eared, two-flowered, twohand, two-headed, two-horse, two-leafed or two- leaved, two-legged, two-lobed, two-masted, two-named, two-part, two- petaled, two-pronged, two-seeded, two-sided, two-story, two-stringed, two-foothed, two-valved, two-winged, and the like. One or two, a phrase often used indefinitely for a small number.

1. The sum of one; the number next greater than one, and next less than three; two units or objects. 2. A symbol representing two units, as 2, II., or ii. In two, asunder; into parts; in halves; in twain; as, cut in two.
Please enter the word that you need defined: nine
Server replied: Eight and one more; one less than ten; as, nine miles. Nine men's morris. See Morris. -- Nine points circle (Geom.), a circle so related to any given triangle as to pass through the three points in which the perpendiculars from the angles of the triangle upon the opposite sides (or the sides produced) meet the sides. It also passes through the three middle points of the sides of the triangle and through the three middle points of those parts of the perpendiculars that are between their common point of meeting and the angles of the triangle. The circle is hence called the nine points or six points circle.

1. The number greater than eight by a unit; nine units or objects. 2. A symbol representing nine units, as 9 or ix. The Nine, the nine Muses.
Please enter the word that you need defined: ^C
```

Client 2 Output:
```
client.exe 127.0.0.1 10230
Connected to server
Please enter the word that you need defined: three
Server replied: One more than two; two and one. "I offer thee three things." 2 Sam. xxiv. 12. Three solemn aisles approach the shrine. Keble. Note: Three is often joined with other words, forming compounds signifying divided into, composed of, or containing, three parts, portions, organs, or the like; as, three-branched, three-capsuled, three-celled, three-cleft, three-edged, three-foot, three-footed, three-forked, three-grained, three-headed, three-legged, three- mouthed, three-nooked, three-petaled, three-pronged, three-ribbed, three-seeded, three-stringed, three-toed, and the like.

1. The number greater by a unit than two; three units or objects. 2. A symbol representing three units, as 3 or iii. Rule of three. (Arith.) See under Rule, n.
Please enter the word that you need defined: vwerijweo
Server replied: Word is not in dictionary.
Please enter the word that you need defined: ^C
```