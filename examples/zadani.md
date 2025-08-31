Aplikace: POZNÁMKOVNÍK
Shrnutí zadání z Progtestu:
Notes je aplikace pro správu poznámek. Aplikace umožňuje vytvářet, upravovat a mazat poznámky a to hned čtyř různých druhů. Těmito druhy jsou klasická textová poznámka, nákupní seznam,
todo list. Tyto poznámky lze ukládat do adresářů, které mohou mít i své podadresáře. Každá poznámka má název, datum vytvoření, štítky a log aktivit, kde se ukládá historie
změn poznámky. Poznámky je možné exportovat a importovat, dále je v nich také možné vyhledávat.

Popis struktury návrhu:
Aplikace je ovládána skrz konzoli. Vše začíná ve třídě Application, kde jsou metody export, import a search, tato třída má pomocnou třídu SearchOpt, která má metody hledání jednotlivých
požadavků filerByDirectory, filterByTitle, filterByDate, filterByTags, filterByText a metodu operator() (funktor), kde lze tyto metody zkombinovat. Dále má pomocnou strukturu Menu, která
zprostředkovává jednoduché rozhraní pro manipulaci s aplikací v konzoli.

Na třídu Application je navázána třída Directory. V této třídě je stromová struktura pro vytváření adresářů a jejich podadresářů, ve kterých jsou poznámky. Obsahuje metody
makeDirectory, openDirectory, closeDirectory.

Třída Note je abstraktní třída, která zajišťuje vytváření, upravování a mazání poznámek. Má abstraktní metody createNote, displayNote a editNote. Dále má metodu deleteNote. Taky má
pomocnou strukturu ActivityLog, kde se evidují změny provedené v poznámce.

Z třídy Note dědí třídy TextNote a List, kde z Listu dědí třídy ShoppingList, ToDoList a CheckList.Třída List obsahuje abstraktní metody addItem, editItem a metodu deleteItem,
které zajišťují přidávání, editování a odebírání jednotlivých položek ze seznamu.


Upřesnění implementace jednotlivých bodů:
1. 3 druhy poznámek, textová poznámka, nákupní seznam, todo list (seznam úkolů) a checklist (kontrolní seznam)
2. adresář bude implementovaný pomocí stromové struktury, atributy jednotlivých poznámek: textová poznámka - nic navíc, nákupní seznam - u každé položky bude cena a celková cena seznamu,
   todo list - okénka u položek [ ], splněné budou [x] a počet splněných z celého listu př. 1/5
3. změny budou provedeny tak, že původní poznámka bude smazána a bude vytvořena nová, v logu aktivit se uloží obě poznámky, káždá s časem vytvoření
4. export bude proveden tak, že obsah poznámky nepošlu do std::cout, ale do souboru příslušného formátu
5. pomocí třídy SearchOpt, viz popis struktury
6. export viz 4., import - načtu text ze souboru