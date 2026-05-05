##########################################
#
#  Makefile pour le TP INF224 C++
#  Compatible macOS / VS Code
#
##########################################

#
# Nom du programme (tu peux changer le nom si tu veux)
#
#
# Fichiers sources (NE PAS METTRE les .h ni les .o, seulement les .cpp)
# ➜ Ajoute ici tes futurs fichiers .cpp au fur et à mesure
#
PROG = myprog
SOURCES = main.cpp Multimedia.cpp Film.cpp Group.cpp MediaManager.cpp

#
# Fichiers objets (ne pas modifier)
#
OBJETS = ${SOURCES:%.cpp=%.o}

#
# Compilateur C++
#
CXX = c++

#
# Options du compilateur C++
#   -g pour debugger, -O optimise, -Wall affiche les warnings
#   -std=c++11 pour avoir C++11
#
CXXFLAGS = -std=c++11 -Wall -g

#
# Options de l'éditeur de liens et librairies (en général vide pour ce TP)
#
LDFLAGS =
LDLIBS  =

##########################################
# Cibles principales
##########################################

# Compilation de l'exécutable
all: ${PROG}

# Lancer le programme
run: ${PROG}
	./${PROG}

# Règle de création de l'exécutable
${PROG}: depend-${PROG} ${OBJETS}
	${CXX} -o $@ ${OBJETS} ${CXXFLAGS} ${LDFLAGS} ${LDLIBS}

# Nettoyer les .o et le fichier de dépendances
clean:
	-@$(RM) *.o depend-${PROG} core 1>/dev/null 2>&1 || true

# Tout nettoyer (y compris l'exécutable)
clean-all: clean
	-@$(RM) ${PROG} 1>/dev/null 2>&1 || true

# Créer une archive tar.gz des sources
tar:
	tar cvf ${PROG}.tar.gz ${SOURCES}

##########################################
# Gestion automatique des dépendances
##########################################

depend-${PROG}:
	${CXX} ${CXXFLAGS} -MM ${SOURCES} > depend-${PROG}

##########################################
# Règles implicites de compilation
##########################################

.SUFFIXES: .cpp .cxx .c

.cpp.o:
	$(CXX) -c $(CXXFLAGS) $(INCPATH) -o $@ $<

.cxx.o:
	$(CXX) -c $(CXXFLAGS) $(INCPATH) -o $@ $<

.c.o:
	$(CC) -c $(CFLAGS) $(INCPATH) -o $@ $<

##########################################
# Inclusion du fichier de dépendances
##########################################

-include depend-${PROG}
