# Příprava na obhajobu zápočtu

## Zpracovaná témata

- Osvětlovací modely: `lambert.frag`, `phong.frag` a `blinn.frag`. Ve scéně 2 jsou vedle sebe koule s konstantní barvou, Lambertem, Phongem a Blinn-Phongem.
- Modelovací transformace: posun, rotace, změna velikosti a dynamické transformace (otáčení, pohyb po úsečce a po Bézierově křivce). Výsledná matice jde do shaderu jako `model_matrix`.
- Zobrazovací transformace: kamera počítá view matici přes `glm::lookAt`. Létá se WASD a rozhlíží se pravým tlačítkem myši.
- Projekční transformace: perspektiva přes `glm::perspective`. Při změně velikosti okna se přepočítá poměr stran, takže koule zůstanou kulaté.
- Skládání transformací: návrhový vzor Kompozit. Ve scéně 1 je vidět, že záleží na pořadí posunu a rotace. Ve scéně 3 Měsíc používá oběžnou dráhu Země.
- Afinní a projektivní prostor: body mají homogenní souřadnici w = 1, takže na ně působí posun. Normály se násobí jen maticí 3×3, posun na ně nepůsobí. Po projekci GPU dělí souřadnice w, skybox toho využívá (`xyww`) a leží tak na vzdálené rovině.
- Textury: načítá je stb_image, generují se mipmapy. UV souřadnice mají importované modely v učebně (scéna 5).
- Skybox: cubemapa ze 6 obrázků ve scéně 5. Kreslí se poslední s testem hloubky `LEQUAL` a bez posunu kamery.
- Základní typy světel: bodové, směrové a reflektor, až 16 světel najednou. Bodová světla a reflektor slábnou se vzdáleností. Ve scéně 4 je Měsíc (směrové), pouliční lampa (reflektor) a světlušky (bodová).
- Reflektor (baterka): reflektor na pozici kamery, svítí směrem pohledu. F ho zapne, G přepíná ostrý a měkký okraj kužele.
- Materiál: barva, lesklost, síla odlesku a textura.
- Více shader programů: scéna vytvoří program při prvním použití. Každý program je pozorovatel kamery (návrhový vzor Observer) a po její změně si nahraje view a projekční matici.
- Identifikace objektů (picking): každý objekt má unikátní ID. Při kliknutí se objekty vykreslí do stencil bufferu a hodnota pod myší řekne, který objekt to je.
- Unproject: z hloubky pod myší a `glm::unProject` spočítám bod ve světě. Klávesa I tam položí kouli, M nastaví dva body, mezi kterými se koule pohybuje.
- Řešení viditelnosti: Z-buffer (`GL_DEPTH_TEST`).
- Popis a načítání modelů: modely ze cvičení jsou pole floatů v `models/*.hpp`, VBO a VAO popisují pozici, normálu, UV nebo barvu.
- Generovaný model loginu: `models/CVI0014.hpp`, je v každé scéně.
- Bézierova křivka: kubika, bod se počítá z Bernsteinových polynomů. Shrek se natáčí podle derivace (scéna 6).
- Spline křivky: 3 kubické segmenty, které sdílí krajní body. Řídicí body jde vybrat a posouvat šipkami. Jeden spoj je C1, druhý jen C0.
- Instancing: 100 000 stébel trávy a 500 stromů, každé jedním draw callem (`glDrawArraysInstanced`).

## Zpracovaná témata mimo probranou látku

- Uniform Buffer Object: všechna světla se nahrají jednou za snímek do jednoho bufferu pro všechny shadery.
- Načítání glTF modelů přes Assimp: učebna, dveře, tabule, postavy a Shrek, i s texturami.
