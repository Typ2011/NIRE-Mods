# Acht Filterreiter und persönliche Favoriten

## Bedienung

Der GM-Objektkatalog im Tab-Menü bietet acht normale Filter-Slots statt vier. Die bisherigen vier Zustände bleiben erhalten; Slot 5 bis Slot 8 starten leer und können wie die vorhandenen Reiter verwendet werden. Dazu kommt ein schmalerer Favoritenreiter mit einem Stern ohne Text. Alle Inhalte sind zentriert. Im Objektkatalog bleiben normale Reiter 100 Einheiten breit, der Sternreiter 64; bei Platzmangel stehen Blätterpfeile bereit. In der GM-Platzierungsleiste füllen die Reiter die zur unteren Vorschau passende obere Zeile; der Stern erhält einen kleineren Anteil. Höhe 52. Die Bündigkeit bezieht sich auf die gesamte obere Zeile einschließlich des vorhandenen Katalogbuttons.

Jede Objektkarte erhält oben rechts den nativen Favoritenstern. Anklicken fügt das Objekt zu den persönlichen Favoriten hinzu; erneutes Anklicken entfernt es. Der Katalog bleibt offen. Der Sternklick darf keine Platzierung starten. Normale Kartenaktivierung bleibt bei der nativen Platzierungslogik.

Im Favoritenreiter gelten dessen Suchtext und aktive Filter weiterhin. Favoriten stammen ausschließlich aus der ohnehin gefilterten nativen Katalogliste. Budget-, Fraktions-, Szenario- und Serverprüfungen werden nicht erweitert oder umgangen. Nicht mehr installierte Mod-Objekte bleiben als gespeicherte Referenz erhalten, erscheinen aber nicht ohne Katalogeintrag.

## Umsetzung

NIRE_CatalogFavorites.c ergänzt die Zustandsliste vor der nativen Editorinitialisierung. Configs/NIRE/CatalogTabs.conf enthält vier zusätzliche leere native Zustände und einen Favoritenzustand. Es werden keine Vanilla-Prefabs oder bestehenden Listen ersetzt. Bereits von anderen Mods hinzugefügte Slots werden nicht entfernt; bei mehr als acht vorhandenen Slots kann die Gesamtzahl deshalb höher sein.

Vanilla stellt gespeicherte Filter nur bei identischer Zustandsanzahl wieder her. Die ergänzte Migration übernimmt bei abweichender Anzahl die vorhandenen Filter und Suchtexte nach Index. Native Speicherung bleibt zuständig für die Filterzustände. Beim Wechsel von zehn auf acht normale Slots bleiben die ersten acht erhalten; Slot 9/10 entfallen. Frühere Such-/Filtereinschränkungen des Favoritenreiters werden bei abweichender Anzahl nicht übernommen. Die persönliche Favoritenliste bleibt erhalten.

Favoriten sind ausdrücklich persönlich und lokal. Sie werden als vollständige Ressourcenreferenzen mit GUID/Pfad unter $profile:NIRE_AdvancedGM_Favorites.json gespeichert, maximal 1024 Einträge. Vor der Übernahme wird eine temporäre Datei geschrieben und die vorherige Datei als .bak gesichert. Bei fehlgeschlagener Speicherung bleibt die bisherige Liste im Speicher unverändert. Nicht lesbare vorhandene Dateien werden nicht überschrieben; der Benutzer erhält beim Sternklick einen Hinweis.

Die Sternressource erbt den nativen WLib_ModularButton_Favorite. Seine GUID B9ADD941B8CD9439 wurde aus den installierten Referenzen in ContentBrowser_ScenarioLine.layout und ServerEntry.layout gelesen. Der Stern wird im bestehenden Karten-Overlay ergänzt. Die eigene Ressource hat GUID B7D10E0000000701, die zusätzliche Zustandskonfiguration B7D10E0000000700.

Die Favoritenansicht bildet einen zusätzlichen Cache aus nativen gefilterten Prefab-IDs. Native Listen werden nicht verändert. Filter- und Erweiterungsänderungen invalidieren den Cache. Nach einem Sternklick wird die Darstellung erst nach Abschluss des Klickhandlers aktualisiert, um kein noch benutztes Widget zu löschen. Die Mausprüfung trennt Sternklick und Kartenplatzierung; Tastaturaktivierung bleibt beim ursprünglichen Pfad.

## Prüfstand

Der Benutzer bestätigt am 2026-10-16 die finale Reiterdarstellung mit „sieht gut aus“: Objektkatalog mit Breite 100 und GM-Leiste bündig zur unteren Vorschau, acht normale Reiter plus Stern und zentrierte Inhalte. Damit ist die bisher offene visuelle Abnahme dieses Layouts erledigt. Die Rückmeldung bestätigt keine gesonderten Persistenz-, Migrations-, Mehrspieler- oder Sonderfalltests.

Reforge hat die installierten Katalog-, Zustands-, Karten-, Reiter-, Datei- und JSON-Schnittstellen geprüft. Builds 24903726/24870687 unverändert. Enfusion-Strukturvalidierung bestanden; bekannte MUI_Button-Indexwarnungen bleiben. Paket-Build erneut fehlgeschlagen: 4294967295, nur Steam-Initialisierung.

Regression ergänzt um zusätzliche Zustände, Favoritenbenennung, gültige/ungültige Listen, JSON-Rundlauf ohne Schreiben der echten Favoritendatei, echten nativen Karten-Overlay-Stern, Klickunterscheidung und Live-Reiteranzahl. Die neuen Tests wurden nicht ausgeführt. Ein erfolgreicher neuer Scriptcompilerlauf ist nicht belegt.

Ein früher gelesener Workbench-Log meldete Unknown class für NIRE_CatalogTabsConfig und NIRE_CatalogFavoriteButton. Der letzte dort belegte Game-Compilerlauf war 18:35:43, vor Anlage dieser Klassen. Ein vollständiger Neustart mit erneuter Kompilierung ist erforderlich; erst danach lassen sich die neuen Ressourcen verlässlich prüfen. Die Meldungen sind damit nicht als behoben oder harmlos bestätigt.

## Reproduzierbare Abnahme

1. Vor dem Wechsel einen bekannten Suchtext und Filter in den bisherigen vier Slots speichern. Workbench/Spiel mit aktuellem Addon vollständig neu starten und Scripts kompilieren.
2. GM öffnen und Tab-Katalog aufrufen. Acht Filter-Slots plus Favoriten prüfen. Vorherige Filter/Suchen müssen erhalten bleiben. Alle zusätzlichen Slots auswählen, eigene Filter speichern, Katalog schließen und wieder öffnen.
3. Bei Charakter, Fahrzeug, Komposition und Systemobjekt den Stern oben rechts anklicken. Der Katalog darf nicht schließen und keine Platzierung darf starten. Goldener Zustand muss beim Seitenwechsel erhalten bleiben.
4. Favoriten öffnen: Nur markierte verfügbare Objekte zeigen. Suche, Labels, Pagination und Entfernen des letzten Eintrags prüfen. Stern erneut anklicken; Objekt muss aus den Favoriten verschwinden. Normaler Kartenklick muss weiterhin platzieren.
5. Vollständig neu starten und Favoriten sowie acht Filter-Slots vergleichen. Zweites Spielerprofil muss eigene Favoriten haben. Ein entfernten Mod-Inhalt darf keinen falschen Katalogeintrag erzeugen.
6. Gesicherte Testkopie einer Favoritendatei verwenden, um unlesbare Daten und fehlende Schreibrechte zu prüfen. Bestehende Daten müssen erhalten bleiben und Fehler sichtbar sein. Echte Favoriten vorher sichern.
7. Kleine Auflösung, UI-Skalierung, Tab-Blättertasten, Tastaturbedienung, Budgetbeschränkungen, reiner Bauteil-/Erweiterungskatalog und andere GM-Mods prüfen.

Die Reiterdarstellung ist vom Benutzer abgenommen. Ein neuer automatisiert belegter Compilerlauf, Regression, Profilspeicherung und Fehlerwiederherstellung, Migration, echte Platzierung und Zusammenspiel mit anderen Mods bleiben ungeprüft. Kommentaränderungen dieses Auftrags sind separat in Docs/Comments.md dokumentiert.
