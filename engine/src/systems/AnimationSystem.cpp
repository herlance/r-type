/*
** EPITECH PROJECT, 2025
** AnimationSystem.cpp
*/

#include "../../include/systems/AnimationSystem.hpp"
#include "../../include/components/AnimationComponent.hpp"
#include "../../include/components/SpriteComponent.hpp"

void AnimationSystem::update(float deltaTime, std::vector<Entity*>& entities)
{
    // Parcours de toutes les entités fournies
    for (auto* e : entities) {
        // Récupération des composants nécessaires : animation et sprite
        auto* anim = e->getComponent<AnimationComponent>();
        auto* spr = e->getComponent<SpriteComponent>();
        if (!anim || !spr) continue; // Si l'un des composants manque, on ignore l'entité

        // 1) Mode indexé prioritaire : si un index d'animation est sélectionné (> 0)
        if (anim->selectedIndex > 0) {
            auto itIdx = anim->animationsByIndex.find(anim->selectedIndex);
            if (itIdx != anim->animationsByIndex.end()) {
                // Récupération des données d'animation associées à l'index
                const auto& A = itIdx->second;

                // Accumulation du temps écoulé et avancée de la frame si le temps est dépassé
                anim->elapsedTime += deltaTime;
                if (anim->elapsedTime >= A.time && A.count > 0 && A.w > 0 && A.h > 0) {
                    anim->elapsedTime = 0.f;              // reset du chrono pour la prochaine frame
                    anim->currentFrame += 1;             // avance la frame

                    // Gestion de la fin d'animation : boucle ou maintient sur la dernière frame
                    if (anim->currentFrame >= A.count)
                        anim->currentFrame = A.loop ? 0 : A.count - 1;

                    // Calcul de la colonne et de la ligne dans la grille de sprites
                    int colCount = (A.cols > 0 ? A.cols : A.count);
                    int col = (colCount > 0 ? anim->currentFrame % colCount : anim->currentFrame);
                    int rowIdx = (colCount > 0 ? anim->currentFrame / colCount : 0);

                    // Calcul du rectangle de la frame courante dans la texture
                    const int left = A.startLeft + col * A.w;
                    const int top  = A.startTop + rowIdx * A.h;
                    spr->rect = { left, top, A.w, A.h };
                } else if (spr->rect.width == 0 || spr->rect.height == 0) {
                    // Initialisation du rect du sprite si jamais il n'est pas défini
                    spr->rect = { A.startLeft, A.startTop, A.w, A.h };
                }
                continue; // on passe à l'entité suivante (mode indexé pris en priorité)
            }
        }

        // 2) Mode nommé : on construit un AnimData par défaut à partir des champs du composant
        AnimationComponent::AnimData ad { anim->frameWidth, anim->frameHeight, anim->frameCount, anim->frameTime, anim->loop, 0, anim->row * anim->frameHeight, 0, anim->row };
        // Si l'animation courante est trouvée dans la map nommée, on l'utilise
        if (auto it = anim->animations.find(anim->currentAnim); it != anim->animations.end()) {
            ad = it->second;
        }

        // Même logique temporelle que pour le mode indexé : on avance la frame si nécessaire
        anim->elapsedTime += deltaTime;
        if (anim->elapsedTime >= ad.time && ad.count > 0 && ad.w > 0 && ad.h > 0) {
            anim->elapsedTime = 0.f;
            anim->currentFrame += 1;

            // Gestion de la fin d'animation (boucle ou maintien)
            if (anim->currentFrame >= ad.count) {
                anim->currentFrame = ad.lp ? 0 : ad.count - 1;
            }

            // Calcul des indices colonne/ligne et du rectangle de la frame dans la texture
            int colCount = (ad.cols > 0 ? ad.cols : ad.count);
            int col = (colCount > 0 ? anim->currentFrame % colCount : anim->currentFrame);
            int rowIdx = (colCount > 0 ? anim->currentFrame / colCount : 0);
            const int left = ad.startLeft + col * ad.w;
            const int top  = ad.startTop + rowIdx * ad.h;
            spr->rect = { left, top, ad.w, ad.h };
        } else if (spr->rect.width == 0 || spr->rect.height == 0) {
            // Initialisation du rect du sprite si jamais il n'est pas défini
            spr->rect = { ad.startLeft, ad.startTop, ad.w, ad.h };
        }
    }
}
