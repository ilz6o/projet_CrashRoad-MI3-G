all:
	gcc -Wall -Wextra src/main.c src/lecture_csv.c src/annee/donnees_annee.c src/annee/menu_annee.c src/age/donnees_age.c src/age/menu_age.c src/crash/donnees_crash.c src/crash/menu_crash.c -o crashTech

clean:
	rm -f crashTech

