add_executable(bonus_especes
        src/main_bonus.c
        src/especes.c include/especes.h
        src/sauver_foret.c include/sauver_foret.h
        src/foret.c include/foret.h
        src/arbre_foret.c include/arbre_foret.h
        src/croissance_lumiere.c include/croissance_lumiere.h
        src/arbre.c include/arbre.h
        src/queue.c include/queue.h
        src/croissance.c include/croissance.h
        src/croissance_step.c include/croissance_step.h
        utils/src/arbres_utils.c utils/include/arbres_utils.h
        utils/src/dessin.c utils/include/dessin.h
        utils/src/alea.c utils/include/alea.h)

target_include_directories(bonus_especes PRIVATE include utils/include)
target_compile_options(bonus_especes PRIVATE -Wall -Wextra)

if (NOT MSVC)
    target_link_libraries(bonus_especes PRIVATE m)
endif ()