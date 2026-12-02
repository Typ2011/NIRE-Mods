# Gemeinsame GM-Kommentare

## Stand

Dokumentationsstand 2026-10-16 nach Benutzerabnahme der Katalog-/GM-Reiterdarstellung. Diese Rückmeldung ist keine gesonderte Funktionsabnahme der Kommentare. Die unten aufgeführten Mehrspieler-, Rechte-, Bearbeitungs- und Synchronisationsprüfungen bleiben offen.

Aktuelle Darstellung: „Kommentar platzieren“ verwendet das Stift-/Bearbeiten-Icon career_edit, „Kommentarliste“ das Listen-Icon listView aus {2EFEA2AF1F38E7F0}UI/Textures/Icons/icons_wrapperUI-64.imageset. Prio-Dropdown 220 × 36 Einheiten; dunkelblaues Dialogtheme mit Türkisakzenten. Prioritätsfarben: Niedrig orange (255/165/0), Mittel dunkelorange (230/92/0), Hoch rot (239/68/68). Kein Prioritätsvorsatz vor dem Welttext, keine neue Taste.

Die Menüregistrierung ist jetzt über Enfusion-MCP geschrieben. Configs/System/chimeraMenus.conf verwendet MenuPresets +{ und enthält das zusätzliche Preset NIRE_Comments. Die ausdrückliche Array-Ergänzung beseitigt das zuvor beanstandete Ersetzungsrisiko; die automatische Prüfung hat diese sicherere Variante angenommen. Die vier bisherigen lokalen Presets bleiben erhalten. Die installierte Vanilla-Datei Configs/Systems/Persistence/Mission.conf belegt dieselbe +{-Syntax für ein Objektarray.

Docs/Comments-menu-registration.patch ist ein überholter Entwurf und darf nicht angewendet werden. Nach der Config-Änderung muss das Addon beziehungsweise Workbench vollständig neu geladen werden; bloßes Script-Reload bestätigt keine neu geladene Menükonfiguration.

Enfusion-Strukturvalidierung bestanden. Paket-Build weiterhin fehlgeschlagen mit 4294967295, Ausgabe nur Steam-Initialisierung. Der neue tatsächliche Menü-Merge und die Dialogöffnung sind noch nicht im Spiel geprüft. Die Regression verlangt jetzt mindestens 64 Presets, alle 59 Vanilla-Preset-Namen, die bisherigen Inventarmenüs und NIRE_Comments.

## Bedienung nach erfolgreicher Registrierung

- Rechtsklick in die Welt: „Kommentar platzieren“ öffnet die Texteingabe für die angeklickte Weltposition.
- Kommentar und Priorität Niedrig, Mittel oder Hoch eingeben; Platzierung bestätigen.
- „Kommentarliste“ im selben Rechtsklickmenü öffnet die Mikes-UI-Liste.
- Einträge zeigen Text, Erstellername, Weltkoordinaten X/Z und Höhe. Hohe Priorität steht zuerst und wird hervorgehoben.
- Eintrag auswählen und „Zur Position“ betätigen: Nur die GM-Kamera bewegt sich.
- „Löschen“ erfordert eine zweite Betätigung. Jeder berechtigte GM/Admin darf Kommentare anderer Ersteller löschen.
- Doppelklick auf einen Weltmarker öffnet seine Bearbeitung. Text und Priorität sind vorbelegt; Speichern erhält Ersteller und Standort.
- Priorität steht nicht mehr vor dem Text: Niedrig ist orange, Mittel dunkelorange und Hoch rot. Die Liste zeigt einen farbigen Indikator.
- Die Priorität wird über ein Dropdown gewählt. Das native Auswahlfeld ist in den Mikes-UI-Dialog eingebettet.
- Es gibt keine neue Taste und keine zusätzliche Eigenschaftenseite.

## Umsetzung und Grenzen

NIRE_WorldCommentComponent verwendet die native SCR_EditableCommentComponent. Das eigene Prefab enthält keine sichtbare Geometrie, keine Kollision und keine normale Kartenmarkerkomponente. Die Weltbeschriftung verwendet die bestehende Editor-Darstellung. NIRE-Kommentare werden bei fehlenden GM-/Adminrechten auch in dieser Darstellung ausgeblendet.

Text, Ersteller und Priorität sind replizierte Eigenschaften. Das Replikations-Prefab nutzt SpatialRelevancy 0 und Streamable Disabled nach installierten Vanilla-Systemprefabs, damit die gemeinsame Liste nicht vom Standort des GMs abhängt. Join-in-Progress ist vorgesehen, aber noch nicht getestet. Normale Clients können Replikationsdaten erhalten; die Umsetzung verspricht unsichtbare Darstellung im normalen Spiel, keine Netzwerk-Geheimhaltung.

Der Server prüft den Besitzer-Editor des RPC, offene GM-/Adminberechtigungen, Text, Priorität, Standort und Änderungsrate. Er ermittelt den Erstellernamen selbst. Nur NIRE-Komponenten sind gültige Löschziele. Die native Delete-Methode erhält NON_DELETABLE; zusätzlich bleibt NON_INTERACTIVE wirksam. Es gibt keine Autorbindung beim Löschen.

Begrenzt auf 128 gleichzeitig vorhandene Kommentare und 240 Zeichen pro Kommentar. Kommentare bestehen aus einer Zeile; Markup und führende Lokalisierungsschlüssel werden abgewiesen. Die erste Fassung hält Kommentare für die laufende Spielsitzung. Gesondertes Speichern über Serverneustarts ist nicht umgesetzt. Neue Texte sind noch nicht mit der Stringtable verknüpft.

## Prüfungen

Installierte Reforge-Quellen wurden für Kommentar-Komponenten, native UI, Berechtigungen, Replikation, Löschung und Kamerabewegung gelesen. Spiel-/Tools-Builds 24903726/24870687 und Quellenindizes sind unverändert aktuell. Der Wissensindex ist nicht aufgebaut; für Mikes-UI werden vorhandene Projektmuster verwendet.

Enfusion-Strukturvalidierung bestanden; MUI_Button ist weiterhin nicht im statischen API-Index. Paket-Build fehlgeschlagen mit 4294967295, Ausgabe nur Steam-Initialisierung. Kein erfolgreicher neuer Compilerlauf und kein Ingame-Test belegt. Der Workbench-NET-API-Zugriff ist nicht erreichbar.

Regression erweitert um Eingabegrenzen, Prioritäten, Markup, Prefab-Ladbarkeit, beide neuen Kontextaktionen und das neue Menü. Die Prüfungen wurden nicht ausgeführt. Die Menüprüfung bleibt bis zum nächsten Lauf ungeprüft.

Reforge kann die lokale Menüdatei nicht auf Merge-Wirkung prüfen, da dieses Projekt nicht als Root indiziert ist. Ein angefragtes früheres Laufzeitprotokoll vom 2026-10-13 ist nicht mehr verfügbar. Frühere dokumentierte 59 erhaltene Vanilla-Menüs sind kein Nachweis für die aktuelle, noch nicht ausgeführte Ergänzung.

Die aktuelle Bearbeitungsfassung verwendet ein dunkelblaues Dialogtheme mit Türkisakzenten. Neue Regression: Dropdown-Ladbarkeit und Auswahl; temporären Kommentar ändern, Text ohne Vorsatz prüfen, Ersteller/Standort erhalten und anschließend bereinigen. Noch nicht ausgeführt. Bei gleichzeitigen Bearbeitungen gilt der zuletzt vom Server angenommene Stand.

## Reproduzierbare Abnahme

1. Addon vollständig neu laden, Scripts kompilieren und NIRE Regressionstest ausführen. Alle 59 Vanilla-Menüs und die bisherigen vier zusätzlichen Presets müssen erhalten bleiben; NIRE_Comments muss als weiteres Preset erscheinen.
2. Mit GM A, GM B, Admin und normalem Spieler testen. GM A platziert einen Kommentar per Rechtsklick. GM B sieht denselben Text am Weltstandort und in der Liste; normale Spieler sehen ihn weder im Spiel noch auf der normalen Karte.
3. Niedrig, Mittel und Hoch prüfen; Ersteller muss dem anfragenden Spieler entsprechen. Koordinaten müssen zur Platzierung passen. Lange Texte, Umlaute, kleine Auflösung und UI-Skalierung prüfen.
4. GM B löscht den Kommentar von GM A. Zweite Bestätigung, Entfernung bei beiden GMs und ungültige/veraltete IDs prüfen. Fremde Entities und geschützte Kommentare dürfen nicht gelöscht werden.
5. GM-Kamera über „Zur Position“ bewegen; Spielercharakter darf sich nicht bewegen. Rechte bei offenem Dialog entziehen; Dialog muss schließen. Normaler Spieler und eingeschränkter Editor dürfen weder erstellen noch löschen.
6. Als weiterer GM nachträglich verbinden und weit entfernte Kommentare vergleichen. Gleichzeitig erstellen/löschen, Dedicated Server, GM-Wechsel und Sitzungsende prüfen.

Ungeprüft bleiben insbesondere Sichtbarkeitsschutz zur Laufzeit, Entfernungssynchronisierung, Join-in-Progress, Dedicated Server, Aussehen und Textdarstellung der Mikes-UI-Liste sowie der tatsächliche Menü-Merge.

Zusätzliche Abnahme der Bearbeitung: Marker ohne Cursorbewegung doppelklicken; nur NIRE-Kommentare dürfen den eigenen Dialog öffnen. Vorbelegung, Abbruch und Speichern prüfen. Alle drei Prioritäten auswählen und Farben auf Welttext und Symbol vergleichen. Im zweiten GM denselben geänderten Marker prüfen. Löschen oder Rechteentzug während offener Bearbeitung muss erkannt beziehungsweise serverseitig abgewiesen werden. Dropdown, UI-Skalierung und Tastaturbedienung bleiben ungeprüft.
