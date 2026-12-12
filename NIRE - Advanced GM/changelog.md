# Changelog

## Rechtsklickmenü mehrspaltig — 2026-12-12

- Ist das Rechtsklickmenü höher als der Bildschirm abzüglich 60 px Rand oben und unten, verteilt `NIRE_ContextMenuColumns.c` die Einträge auf bis zu vier Spalten (`UI/layouts/NIRE/NIRE_ContextMenuColumns.layout`). Die Menüposition wird zusätzlich in den Bildschirm geklemmt, weil Vanilla ein überhohes Menü sonst oberhalb des Bildschirms platzieren kann.
- Testeinträge: 30 wirkungslose „Mock action NN“ aus `Configs/NIRE/MockContextActions.conf` (`NIRE_MockContextAction`). Schalter `NIRE_SHOW_MOCK_ACTIONS` in `NIRE_ContextActionsEditorComponent.c`; vor Veröffentlichung auf `false` setzen.
- Strukturprüfung bestanden (drei bekannte `MUI_Button`-Warnungen). Ungeprüft: Scriptkompilierung, ob `Widget.AddChild` eine bereits eingehängte Schaltfläche umhängt, Spaltenbreite und -höhe im Spiel (Höhenschätzung nutzt wie Vanilla 34 px je Zeile), Verhalten bei anderen Auflösungen und Mod-Menüs.

## GM-Menü und Sprachsperren-Hilfe — 2026-12-01

### Deutsch

- „Inventar bearbeiten“ zeigt das Vanilla-Rucksacksymbol im Rechtsklickmenü.
- Die Fraktionsauswahl in den GM-Eigenschaften verwendet ein breiteres Dropdown.
- Die Beschreibung von „Spieler muten“ nennt den integrierten Vanilla-Sprachchat und erklärt die Ausnahme für externe Sprachsysteme wie Coalition VON über TeamSpeak. Stringtable und alle 13 Laufzeittabellen sind aktualisiert.
- Der Nutzer hat das Update im Spiel bestätigt. Die Strukturprüfung bestand mit drei bekannten `MUI_Button`-Indexwarnungen. Der automatisierte Paket-Build brach bei der Steam-Initialisierung mit `4294967295` ab.

### English

- **Edit Inventory** now uses the vanilla backpack icon in the context menu.
- The Game Master faction picker now uses a wider dropdown to give long faction names more room.
- The **Mute Player** help text now explains in all 13 languages that muting applies only to vanilla in-game voice chat. External voice systems such as Coalition VON over TeamSpeak are unaffected.

## Vollständige Lokalisierung in 13 Sprachen — 2026-11-29

- Stringtable von 43 auf 161 Schlüssel (Präfix `NIREAGM-`) erweitert, jeweils in cs_cz, de_de, en_us, es_es, fr_fr, it_it, ja_jp, ko_kr, pl_pl, pt_br, ru_ru, uk_ua und zh_cn. Neu: Kommentare, Inventar, Teleportdialog, Sichtprüfung, Favoriten, Fehlermeldungen und Admin-Eigenschaften.
- Scripts, Layouts und Configs (PlayerContextActions, TeleportPlayerDialog, CatalogTabs, keyBindingMenu, Admin.conf, NIRE_InventoryActions, NIRE_PlacementSight) verwenden jetzt die Schlüssel statt fest eingetragenem Deutsch. Dynamische Namen bleiben unübersetzt; Platzhalter `%1`–`%3` werden auf dem anzeigenden Client eingesetzt.
- Serverseitige Fehlermeldungen (Teleport, Kommentare) werden als Schlüssel übertragen und auf dem anzeigenden Client übersetzt.
- Statisch geprüft: 13 Laufzeitdateien mit identischer ID-Reihenfolge, gleiche Platzhalter je Schlüssel, keine leeren Texte, alle verwendeten Schlüssel vorhanden. Enfusion-Strukturvalidierung bestanden (drei bekannte MUI_Button-Warnungen).
- Ungeprüft: Scriptkompilierung (Workbench-NET-API nicht erreichbar), Sprachumschaltung und Textbreiten im Spiel, Übersetzungsqualität durch Muttersprachler, ob MUI-Labels `WidgetManager.Translate`-Ergebnisse unverändert anzeigen. Die ältere Meldung zur Stringtable in modplan.md (34 Schlüssel, Menü nicht angebunden) ist damit überholt.

## Zeitbegrenzte Sprachsperre im Game Master — 2026-11-24

- „Spieler muten“ als Dropdown in den bestehenden GM-Charaktereigenschaften ergänzt. Nach Doppelklick auf einen Spieler stehen 5, 15, 30 und 60 Minuten zur Auswahl. Der betroffene Spieler erhält einen Countdown oben rechts.
- Rechte, Ziel und Dauer werden auf dem Server geprüft. Der betroffene Client setzt die Sperre im Vanilla-Sprachcontroller um. Die Sperre gilt für die aktuelle Verbindung.
- Enfusion-Strukturvalidierung bestanden. Paket-Build mit Code `4294967295` abgebrochen. Scriptkompilierung, Laufzeit-Merge und Mehrspielertest sind offen.
- Startfehler am 26.11.2026 korrigiert: Serverzeit über `ChimeraWorld`, Countdown mit einfacher Modulo-Zuweisung. Strukturprüfung bestanden. Paket-Build bei der Steam-Initialisierung mit `4294967295` abgebrochen. Kompilierung und Mehrspielertest bleiben offen.
- HUD-Hinweis mit Abstand zum rechten Bildschirmrand verankert. „Entmuten“ im vorhandenen Dropdown ergänzt. Strukturprüfung bestanden. Build bei Steam-Initialisierung abgebrochen. Darstellung und Entmuten im Mehrspielertest bleiben offen.
- Beim Entmuten wird die aktuelle Serverzeit als Ablaufzeitpunkt gesetzt. Damit entfällt die vom Compiler abgelehnte Zuweisung einer Ganzzahl an `WorldTimestamp`. Die Strukturprüfung bestand erneut. Der Paket-Build brach bei der Steam-Initialisierung ab. Scriptkompilierung und Laufzeittest bleiben offen.
- Der HUD-Hinweis zur Sprachsperre hat einen dunkelroten Hintergrund und nennt den Game Master sowie die verbleibende Zeit. Strukturprüfung bestanden. Build und Darstellung im Spiel bleiben offen.
- Der HUD-Hinweis zur Sprachsperre wird über `NIREAGM-VoiceMuteNotice` in der Sprache des Zielclients angezeigt. Alle 13 Laufzeittabellen enthalten den Schlüssel mit identischer Reihenfolge und intakten Countdown-Platzhaltern. Strukturprüfung bestanden. Der Build brach bei der Steam-Initialisierung ab. Sprachwechsel und Textbreite im Spiel bleiben offen.
- Die GM-Eigenschaften in `Edit.conf` verwenden Sprachschlüssel für Titel, Hilfen, Formation, Spielerrollen und das Sprachsperren-Dropdown. Alle 26 Menütexte wurden gegen die 13 Laufzeittabellen geprüft, einschließlich deutscher Umlaute. Die Strukturprüfung bestand. Der Paket-Build brach bei der Steam-Initialisierung ab. Die Anzeige im Spiel und der Laufzeit-Merge bleiben offen.
- Im GM-Eigenschaftenmenü bedeutet „Verwundbar: Ja“, dass normaler Schaden möglich ist. „Nein“ aktiviert den NIRE-Schadensschutz. Der vorhandene Spawn-Schutz bleibt erhalten. Die separate Admin-Liste behält ihre bisherige Option. Nachtest im Spiel: Standardwert prüfen, „Nein“ anwenden und Schaden prüfen, dann „Ja“ anwenden und nach Ende des Spawn-Schutzes erneut Schaden prüfen.
- Im GM-Eigenschaftenmenü heißt die Option „Sichtbar“. „Ja“ zeigt den Charakter, „Nein“ aktiviert die vorhandene Unsichtbarkeit einschließlich Ausschluss aus der KI-Zielerfassung. Titel und Hilfe sind in 13 Sprachen hinterlegt. Nachtest: mit einem zweiten Client und einer KI „Nein“ anwenden, Sichtbarkeit und Zielerfassung prüfen, dann mit „Ja“ wiederherstellen. Strukturprüfung bestanden. Build bei Steam-Initialisierung abgebrochen.

## Einstellbare Tastenbelegung für die Sichtprüfung — 2026-11-19

Die Aktion „Sichtprüfung“ ist für die native Tastenbelegung unter „Game Master“ registriert. F11 ist die Standardtaste. Der Menüeintrag und die Eingabequelle verwenden dasselbe Preset `down`. Der Menü-Override ergänzt die bestehende Kategorie über ihre Vanilla-Element-ID und hängt den Eintrag an. Beide Arrays verwenden `+{`. Die Ressourcen-GUID ist in den installierten Einstellungen-Scripts referenziert.

Ingame-Abnahme: In den Steuerungseinstellungen unter „Game Master“ die Sichtprüfung suchen, eine freie Ersatztaste zuweisen und speichern. Im GM prüfen, dass die neue Belegung umschaltet und F11 nach Entfernen seiner Belegung wirkungslos ist. Einstellung nach Neustart prüfen und Standardbelegung wiederherstellen. Vorhandene Kategorien und GM-Aktionen gegenprüfen.

Statischer Abgleich zwischen Script, Eingabequelle und Menü sowie Enfusion-Strukturvalidierung bestanden. Drei bekannte `MUI_Button`-Indexwarnungen bleiben. Reforge konnte den lokalen Override nicht im GUID-Index auflösen. Der Paket-Build endete mit Code `4294967295`. Laufzeit-Merge, Scriptkompilierung und Ingame-Abnahme sind offen.

## Hotkey für die Sichtbarkeitsprüfung — 2026-11-19

F11 schaltet die Sichtbarkeitsprüfung im GM-Bearbeitungsmodus lokal ein oder aus. Sie startet eingeschaltet. Der Umschaltzustand gilt für die lokale Editor-Komponente und wird nicht im Profil gespeichert. Ein kurzer Hinweis bestätigt den Zustand. Beim Ausschalten verschwindet der Cursorhinweis sofort und die Vorschau sendet keine neuen Sichtanfragen. Die serverseitige Rechte- und Eingabeprüfung bleibt bestehen.

Reforge fand in den installierten Vanilla-Aktionen keine F11-Belegung (Spiel 26266485, Tools 26257418). Der Override für `EditorEditModeContext` verwendet die Vanilla-GUID `55B4E45248969913` und ergänzt das Actions-Array mit `+{`. Reforge konnte die lokale Datei nicht im GUID-Index auflösen. Der Laufzeit-Merge bleibt ungeprüft.

Ingame-Abnahme: Im GM eine Platzierungsvorschau öffnen und F11 gedrückt halten. Der Zustand soll genau einmal wechseln und der Cursorhinweis sofort verschwinden. F11 loslassen und erneut drücken. Der Hinweis soll mit einem frischen Ergebnis zurückkehren. Den Wechsel ohne aktive Vorschau wiederholen und außerhalb des GM sicherstellen, dass F11 die Prüfung nicht umschaltet. Bestehende Aktionen wie Ebenenwechsel gegenprüfen.

Enfusion-Strukturvalidierung bestanden mit drei bekannten `MUI_Button`-Indexwarnungen. Der Paket-Build konnte die Abhängigkeit `58D0FB3206B6F859` nicht laden und brach vor der Projektinitialisierung ab. Aktuelle Scriptkompilierung und Ingame-Abnahme sind offen.

## Kompatibilität: Namenskonflikt in HasRole — 2026-10-29

- Ein fremder Workbench-Log mit großem Modset zeigte als ersten NIRE-Fehler `NIRE_PlayerRoleEditorAttribute.c,28: Undefined function 'SCR_ChimeraCharacter.NIRE_GetPlayerRole'`, direkt nach der Warnung `Possible variable name conflict 'player'` in Zeile 27. Ein anderer Mod ergänzt SCR_ChimeraCharacter um ein Mitglied namens `player`; dieses verdeckt in der Modded-Methode HasRole die gleichnamige lokale Variable, sodass der Aufruf auf dem Charakter statt auf dem Controller landete. Ohne diesen Mod kompiliert es, daher funktionierte NIRE allein.
- Lokale Variable in `nirePlayerController` umbenannt. Keine Logikänderung. Welcher Mod das Mitglied ergänzt, ist nicht ermittelt (gepackte Addons).
- Weitere Fehler im selben Log (Vanilla-Dateien mit Tuple1/Tuple2, map-Parametern, SCR_ScenarioFrameworkParam sowie EDF_DbFindConditionEvaluator.c aus EnfusionPersistenceFramework) betreffen keine NIRE-Dateien; sie sind vermutlich Folgefehler oder Inkompatibilitäten anderer Mods. Neue Kompilierung mit diesem Modset ungeprüft.

## Aktueller Stand und Benutzerabnahme — 2026-10-16

Der Benutzer bestätigt nach der letzten Anpassung: „sieht gut aus“. Diese Abnahme gilt für die zuletzt gezeigte Reiterdarstellung: acht normale Filterreiter plus Favoritenstern, zentrierte Inhalte, Objektkatalog mit Breite 100 und GM-Leiste bündig zur Vorschau darunter. Sie ersetzt frühere offene visuelle Abnahmen dieses Layouts, aber keine gesonderten Funktions-, Persistenz- oder Mehrspielertests.

Finale Vorgaben: Objektkatalog normale Reiter 100, Stern 64, Höhe 52; GM-Reiter füllen die obere Zeile einschließlich des vorhandenen Katalogbuttons passend zur unteren Vorschau, Sterngewicht 0,64. Zusätzliche leere Filter verwenden die Vanilla-Benennung. Favoriten bleiben persönlich mit Stern oben rechts an Objektkarten. Keine neue Taste. Kommentaraktionen nutzen Stift- und Listenicon; Prio-Dropdown 220 × 36. Kommentar-Bearbeitung per Doppelklick und farbige Prioritäten bleiben umgesetzt, jedoch ohne gesonderte Funktionsabnahme in dieser Rückmeldung.

Letzte Enfusion-Strukturprüfung bestanden mit drei bekannten MUI_Button-Indexwarnungen. Letzter Paket-Build fehlgeschlagen (4294967295, nur Steam-Initialisierung). Kein neuer automatisiert belegter Compiler- oder Regressionserfolg. Der Benutzer sieht die Darstellung im Spiel; daraus wird keine separate technische Testabdeckung abgeleitet.

Offene Fortsetzung bei neuem Auftrag:

1. Aktuellen Compilerlog und Regression prüfen; Menü-Merge mit allen 59 Vanilla-Presets sowie insgesamt mindestens 64 Presets bestätigen. Workbench-NET-API war zuletzt nicht erreichbar.
2. Favoriten hinzufügen/entfernen, normale Platzierung, Profilpersistenz und Wiederherstellung, Migration auf acht Slots sowie kleine Auflösungen und fremde GM-Mods prüfen. Erste acht normale Filter werden übernommen; alte Slots 9/10 entfallen. Favoritenliste bleibt separat erhalten, frühere Such-/Filtereinschränkungen des Favoritenreiters werden bei abweichender Slotanzahl nicht übernommen.
3. Kommentare mit zweitem GM/Admin und normalem Spieler testen: Erstellen, Doppelklick-Bearbeitung, Farben, gemeinsames Löschen, Rechteentzug, Dedicated Server und Join-in-Progress. Keine Zusage der Netzwerk-Geheimhaltung oder Persistenz über Serverneustarts.
4. Sichtlinienkorrektur vor dem eigenen Spieler physisch prüfen. Der Hinweis erscheint laut früherem Screenshot; die Korrektur der falsch negativen Meldung ist nicht erneut bestätigt.
5. Fahrzeug-, Profil- und Fraktionsmeldungen weiter eingrenzen. SlidingTrackMaterial sowie zwei BRDM2- und vier BTR70-Parent-Felder sind in installierten Vanilla-Prefabs belegt; Ursache und Wirkung der Ladefehler bleiben offen. Keine Fahrzeugdaten entfernt.
6. Sprachintegration und autorisierte, bisher blockierte Hilfetextkorrekturen bleiben offen. Vorhandene Stringtable enthält 34 Schlüssel, 13 Sprachen und 442 Übersetzungen; Menü-/Scripttexte sind noch nicht angebunden.

Dieser Auftrag aktualisiert ausschließlich Dokumentation. Frühere datierte Abschnitte bleiben als Verlauf erhalten; bei abweichenden Reiterzahlen und Prüfständen gilt dieser aktuelle Abschnitt.

## GM-Reiter bündig zur Vorschau — 2026-10-16

- Nur die GM-Platzierungsleiste (m_bDisplayContentOnly) verwendet jetzt Füllmodus. Ihre obere Zeile wird horizontal auf die Breite der gemeinsamen Struktur mit der unteren Vorschau gestreckt; der native Tabs-Container erhält ausdrücklich LayoutSizeMode.Fill. Dieser zuvor fehlende Schritt gibt den einzelnen Reitern tatsächlich die verfügbare Breite.
- Acht normale GM-Reiter teilen den Platz oberhalb der Vorschau, einschließlich des vorhandenen Katalogbuttons und Abstands. Der Stern erhält relatives Füllgewicht 0,64. Die GM-Blättercontainer werden wieder wie im nativen Layout verborgen. Zentrierung und Höhe 52 bleiben erhalten.
- Objektkatalog bleibt bei fester normaler Breite 100, Sternbreite 64 und nativer Blättersteuerung. Keine Filter-/Favoritendaten geändert.
- Installierte PlacingMenu-Struktur und LayoutSlot-/AlignableSlot-Signaturen über Reforge geprüft; Builds unverändert 24903726/24870687. Enfusion-Strukturvalidierung bestanden (drei bekannte MUI_Button-Indexwarnungen). Paket-Build fehlgeschlagen (4294967295, nur Steam-Initialisierung).
- Reproduzierbare Abnahme: Scripts neu laden, GM-Platzierungsleiste öffnen und linke/rechte Außenkante der oberen Zeile mit dem unteren Vorschaufenster vergleichen. Alle acht Filter plus Stern auswählen und aktive Filter prüfen. Objektkatalog öffnen: Breite 100 und Blättern müssen erhalten bleiben. Mehrere Auflösungen/UI-Skalierungen prüfen. Neue Kompilierung, Bündigkeit und Bedienung bleiben ungeprüft; zusätzliche Reiter fremder Mods können die Darstellung weiter verdichten.

## Reiterbreite auf 100 angepasst — 2026-10-16

Auf Benutzerwunsch feste Breite der normalen Filterreiter von 180 auf 100 Einheiten reduziert, gemeinsam im Katalog und in der GM-Platzierungsleiste. Favoritenbreite 64, Höhe 52, Zentrierung und Blättersteuerung bleiben erhalten. Enfusion-Strukturprüfung bestanden; drei bekannte MUI_Button-Indexwarnungen bleiben. Keine neue Kompilierung oder visuelle Abnahme durchgeführt. Prüfung: Addon neu laden und Breite sowie Erreichbarkeit aller Reiter in beiden Ansichten kontrollieren. Kein erfolgreicher Paket-Build belegt.

## Feste Reiterbreite im Katalog und GM — 2026-10-16

- Der Benutzer meldet weiterhin zu schmale Reiter. Füllmodus durch feste Breite 180 ersetzt, gemeinsam für ContentBrowser.layout und PlacingMenu.layout über deren vorhandene SCR_ContentBrowserStateManagerEditorUIComponent. Favoritenstern erhält Breite 64; Höhe 52 und Zentrierung bleiben erhalten.
- Native Blättersteuerung wieder sichtbar gemacht, einschließlich des in der GM-Leiste ausgeblendeten/deaktivierten rechten Containers. Bei zu schmaler verfügbarer Fläche verwendet die native TabView ihre Überlaufnavigation statt die Felder zusammenzudrücken. Acht normale Filter bleiben erhalten; nicht zwingend alle gleichzeitig sichtbar.
- Native Layouts, Größenbehandlung und Überlaufberechnung mit aktuellen installierten Reforge-Quellen geprüft (Builds 24903726/24870687). Enfusion-Strukturprüfung bestanden, bekannte MUI_Button-Indexwarnungen bleiben. Paket-Build fehlgeschlagen (4294967295, nur Steam-Initialisierung).
- Reproduzierbare Abnahme: Addon vollständig neu laden. Im Tab-Katalog und in der GM-Platzierungsleiste breite normale Reiter und schmalen zentrierten Stern prüfen. Bei kleiner Auflösung nach rechts/links blättern; alle acht Filter und Favoriten müssen erreichbar bleiben. Auswahl, Suche und aktive Filter danach prüfen. Neue Kompilierung, Darstellung und Blätterbedienung in beiden Ansichten bleiben ungeprüft.

## Acht Filterreiter und zentrierter Inhalt — 2026-10-16

- Benutzer reduziert den gewünschten Umfang von zehn auf acht normale Filterreiter plus Favoritenstern. Konfiguration enthält vier zusätzliche Zustände und Favoriten; Initialisierung und Regressionserwartungen angepasst. Fremde zusätzliche Zustände werden weiterhin nicht gelöscht.
- Native Füllbreite verteilt den verfügbaren Raum auf weniger Reiter. Inhalt aller Reiter horizontal und vertikal zentriert; asymmetrische Text-/Iconabstände entfernt. Höhe bleibt 52, Favoriten bleibt ohne Text.
- Migration übernimmt bei abweichender Anzahl nur normale Filter bis zum Favoritenindex. Damit wird der frühere Slot 9 nicht als neuer Favoritenfilter übernommen. Erste acht normale Filter bleiben erhalten; alte Slots 9/10 entfallen. Die separate persönliche Favoritendatei bleibt unverändert. Gespeicherte Such-/Filtereinschränkungen des früheren Favoritenreiters werden bei dieser Migration nicht übernommen.
- Fahrzeuglog untersucht: SlidingTrackMaterial steht im installierten M151A2.et:548 (SCR_VehicleDustPerWheel). Parent steht an zwei Wheel-Einträgen im BRDM2_base.et und vier im BTR70_Base.et. Keine entsprechenden NIRE-Overrides gefunden. Die Engine weist diese Felder zurück; Ursache und Laufzeitwirkung sind nicht nachgewiesen. Keine Fahrzeugfelder entfernt und keine Behebung behauptet. Zur Eingrenzung dieselbe Welt mit gleichem Vanilla-Datenstand ohne Zusatzmods vergleichen.
- Reforge-Indizes aktuell, Builds 24903726/24870687. Enfusion-Strukturvalidierung bestanden (drei bekannte MUI_Button-Indexwarnungen). Paket-Build fehlgeschlagen (4294967295, nur Steam-Initialisierung). Regression angepasst, nicht ausgeführt. Neue Kompilierung, neun sichtbare Reiter, Zentrierung mit leeren/aktiven Filtern, UI-Skalierung und Migration bleiben ungeprüft.

## Stift, Liste und Favoritenstern — 2026-10-16

- Kommentar platzieren verwendet jetzt career_edit (Stift/Bearbeiten), Kommentarliste listView aus der installierten icons_wrapperUI-64.imageset (GUID 2EFEA2AF1F38E7F0). Benannte Einträge und SCR_UIInfo-Imagesetdarstellung anhand installierter Quellen geprüft.
- Favoritenreiter zeigt ausschließlich favourite aus demselben Imageset; Text, Suchsymbol, Filterzähler und aktive Filtersymbole werden im Reiter ausgeblendet. Suche und Filterung selbst bleiben aktiv. Die interne Benennung Favoriten bleibt erhalten.
- Favoriten erhält Füllgewicht 0,45 statt 1. Dadurch steht den zehn übrigen Reitern mehr Breite zur Verfügung; die gesamte Leiste bleibt im vorhandenen Katalogbereich. Reiter und Leiste von 48 auf 52 Einheiten erhöht.
- Enfusion-Strukturvalidierung bestanden (drei bekannte MUI_Button-Indexwarnungen). Paket-Build fehlgeschlagen (4294967295, nur Steam-Initialisierung). Keine erfolgreiche neue Kompilierung oder GUI-Abnahme belegt. Vollständig neu laden und Stift-/Listenicons, Stern ohne Text auch bei aktiver Suche, alle Filterreiter und UI-Skalierung prüfen. Bei kleinen Auflösungen bleibt enge Textdarstellung möglich.

## Kommentaricons und etwas größere Felder — 2026-10-16

- Rechtsklickaktionen erhalten installierte Vanilla-Icons: Kommentar platzieren verwendet ContextAction_Ping_GM (1FF4CE87422C4898), Kommentarliste verwendet das Dokument-/Eigenschaftensymbol ContextAction_Properties (FDDA5068A208FC4E). Referenzen über installierte Shared.conf und TempEdit.conf geprüft; bestehende Aktionen bleiben erhalten.
- Prio-Dropdown samt Host auf 220 × 36 Einheiten vergrößert. Katalogreiter und zugehörige Leiste auf 48 Einheiten Höhe gesetzt. Der native Füllmodus bleibt erhalten, damit die Gesamtbreite weiterhin zur Katalogfläche passt.
- Enfusion-Strukturvalidierung bestanden, drei bekannte MUI_Button-Indexwarnungen. Paket-Build weiterhin fehlgeschlagen (4294967295, Ausgabe nur Steam-Initialisierung). Neue Kompilierung, Icondarstellung, Dropdown, Reiterhöhe und Bündigkeit bei verschiedenen UI-Skalierungen bleiben ungeprüft. Abnahme: Addon vollständig neu laden, beide Rechtsklickaktionen sowie Kommentar- und Katalogdialog öffnen und Darstellung prüfen.

## Kompakte Priorität und native Katalogreiter — 2026-10-16

- Prio-Dropdown im Kommentardialog von voller Inhaltsbreite (952 × 44) auf 200 × 32 Einheiten verkleinert; Host und Layout stimmen überein.
- Sechs zusätzliche Filterzustände verwenden jetzt wie die vier Vanilla-Zustände den Sprachschlüssel #AR-Editor_ContentBrowser_State_NoFilters. Aktive Filter behalten die native Symbolanzeige; Favoriten bleibt separat benannt.
- Alle Katalogreiter verwenden den dokumentierten nativen Füllmodus (m_fTabWidth = -1), damit sie sich die vorhandene Katalogbreite teilen. Je Reiter bleibt ein aktives Filtersymbol sichtbar; weitere Filter erscheinen über den nativen Zähler. Keine Änderung an gespeicherten Filterdaten.
- Installierte Builds 24903726/24870687 und relevante Vanilla-Ressourcen über Reforge geprüft. Enfusion-Strukturvalidierung bestanden, bekannte drei MUI_Button-Indexwarnungen bleiben. Paket-Build fehlgeschlagen (4294967295, nur Steam-Initialisierung).
- Abnahme offen: Katalog öffnen, Bündigkeit zur unteren Katalogfläche, alle elf Reiter, leere/aktive Filter, lange übersetzte Namen und UI-Skalierung prüfen. Kommentar erstellen/bearbeiten und kleines Dropdown öffnen. Neue Kompilierung, GUI und Regression nicht bestätigt; bei sehr kleiner Auflösung kann die Textdarstellung eng werden.

## Compilerkorrektur Favoritenstern — 2026-10-16

Beide SetToggled-Aufrufe in NIRE_CatalogFavoritesUI.c auf die installierte Signatur von SCR_ModularButtonComponent korrigiert: SetToggled(bool toggled, bool invokeOnToggled = true, bool instant = false). Die vorherige Fassung verwendete irrtümlich vier Argumente aus einer anderen Buttonklasse. Die Aufrufe verwenden jetzt false für Ereignisauslösung und true für sofortige Darstellung.

Enfusion-Strukturvalidierung bestanden, drei bekannte MUI_Button-Indexwarnungen bleiben. Paket-Build erneut fehlgeschlagen (4294967295, Ausgabe nur Steam-Initialisierung); kein erfolgreicher neuer Compilerlauf belegt. Die weiteren gemeldeten Vanilla-Scriptfehler können Folgefehler sein, sind aber ohne neuen Compilerlog nicht eingeordnet. Keine Vanilla-Dateien geändert. Scripts neu laden und verbleibende erste Fehlermeldung prüfen. Favoritenbedienung, Profilpersistenz und Multiplayer bleiben ungeprüft.

## GM-Katalog: zehn Reiter und Favoriten — 2026-10-16

- Benutzer präzisiert: Zehn gespeicherte Filterreiter statt vier, keine zusätzlichen Objektkategorien. Dazu eigener Favoritenreiter und anklickbarer Stern oben rechts auf jeder Karte.
- Neue Scripts NIRE_CatalogFavorites.c und NIRE_CatalogFavoritesUI.c ergänzen sechs native Zustände und Favoriten, erhalten bisherige Filter/Suchen beim Wechsel der Zustandsanzahl und verwenden die native Reiterleiste mit kompakteren Reitern.
- Persönliche Favoriten als GUID/Pfad-Referenzen in eigener Profil-JSON-Datei mit temporärer Ausgabe und Sicherung; beschädigte vorhandene Daten werden nicht überschrieben. Bei Speicherfehlern bleibt die vorige Liste aktiv. Keine globale Freigabe oder Änderung von Platzierungsrechten.
- Native Favoritenstern-Ressource im vorhandenen Karten-Overlay ergänzt. Maus-Sternklick von Platzierung getrennt; Aktualisierung nach Klickdispatch. Favoritenansicht filtert nur die ohnehin erlaubten nativen Katalogergebnisse.
- Keine Vanilla-Ressourcen überschrieben. Neue eigene Konfiguration und eigenes Layout mit GUIDs B7D10E0000000700/0701. Native Stern-GUID aus installierten Layoutreferenzen geprüft.
- Regression um Zustandskonfiguration, JSON-Rundlauf, Listengrenzen, native Kartenintegration, Klickunterscheidung und Live-Reiterzahl ergänzt; nicht ausgeführt.
- Enfusion-Strukturprüfung bestanden. Paket-Build fehlgeschlagen (4294967295, nur Steam-Initialisierung). Neues Scriptcompile nicht belegt. Aktuelle Unknown-class-Meldungen zu den neuen Ressourcen stammen aus einer Sitzung, deren letzter Compilerlauf vor Anlage der Klassen liegt; vollständiger Neustart und anschließende Prüfung nötig.
- Docs/CatalogFavorites.md enthält Bedienung und Abnahme. GUI, zehn Slots mit Favoriten, Profilpersistenz/-wiederherstellung, Migration, Platzierung, UI-Skalierung und Mod-Kompatibilität bleiben ungeprüft. Doppelklick-Bearbeitung und Prioritätsfarben der Kommentare bleiben ebenfalls bis zur Ingame-Abnahme ungeprüft.

## Kommentare bearbeiten und Prioritätsfarben — 2026-10-16

- Doppelklick auf einen NIRE-Kommentar nutzt die vorhandene SCR_OpenAttributeWindowContextAction und öffnet den Bearbeitungsdialog mit Text und aktueller Priorität. Vanilla-Verhalten anderer Entities und Prüfung auf Cursorbewegung bleiben erhalten; InheritedAttribute() bewahrt Container-Metadaten.
- Eigener serverseitiger Änderungs-RPC prüft offene GM-/Adminrechte, Änderungsrate, gültigen Text, Priorität, NIRE-Zieltyp und NON_INTERACTIVE. Änderung betrifft denselben Marker; Ersteller und Standort bleiben erhalten. Gleichzeitige Bearbeitungen verwenden den zuletzt vom Server akzeptierten Stand.
- Prioritätsvorsatz aus Kommentartext entfernt. Text und Symbol verwenden Niedrig = Orange (255/165/0), Mittel = Dunkelorange (230/92/0), Hoch = Rot (239/68/68). Die Liste verwendet dieselben Farben als schmalen Indikator.
- Zyklischen Prioritätsbutton durch natives XComboBoxWidget mit Niedrig/Mittel/Hoch im Mikes-UI-Dialog ersetzt. Einbettung folgt dem vorhandenen nativen Vorschau-Muster; neues Layout NIRE_CommentPriority.layout mit eigener GUID B7D10E0000000630.
- Dialogpalette auf dunkles Marineblau, Türkisakzente und hellere Schrift umgestellt. Kein weiterer Menü-Preset nötig.
- Enfusion-Strukturprüfung bestanden; bekannte MUI_Button-Indexwarnungen bleiben. Paket-Build fehlgeschlagen (4294967295, nur Steam-Initialisierung). Regression um echtes Dropdown und einen temporären Kommentar-Änderungstest im lokalen Server-Testspiel ergänzt, aber nicht ausgeführt.
- Neu kompilieren und prüfen: Doppelklick ohne Cursorbewegung, Vorbelegung und Speichern, Erhalt von Ersteller/Standort, alle Farben, Dropdown-Maus-/Tastaturbedienung, Abbruch, Rechteentzug und zwischenzeitliches Löschen durch anderen GM. GUI, echter RPC, Multiplayer, Dedicated Server und Join-in-Progress ungeprüft.

## Kommentarmenü registriert — 2026-10-16

Die fehlende Menüregistrierung ist behoben: Configs/System/chimeraMenus.conf enthält NIRE_Comments und verwendet nun ausdrücklich MenuPresets +{. Diese sicherere Ergänzung wurde von der automatischen Prüfung angenommen; die früheren Ablehnungen betrafen die Fassung ohne ausdrücklichen Append-Operator. Installierte Referenz für +{ bei Objektarrays: Configs/Systems/Persistence/Mission.conf, PersistentStates. Alle vier bisherigen lokalen Menü-Presets bleiben erhalten. Keine Umgehung über andere Schreibwerkzeuge.

Enfusion-Strukturvalidierung bestanden; bekannte MUI_Button-Indexwarnungen bleiben. Paket-Build weiterhin fehlgeschlagen (4294967295, nur Steam-Initialisierung). Regression auf mindestens 64 Presets, alle 59 Vanilla-Namen und vorhandene Inventarmenüs erweitert. Noch kein neuer Laufzeit-Merge oder erfolgreicher Dialogtest belegt. Addon/Workbench vollständig neu laden und anschließend Kommentar platzieren, Kommentarliste sowie Regression prüfen. Weltanzeige, Multiplayer, Löschschutz und Join-in-Progress bleiben ungeprüft. Docs/Comments.md beschreibt den aktuellen Stand; der alte Patchentwurf ist als überholt markiert.

## Compilerkorrektur Kommentardialog — 2026-10-16

Der Benutzerlog meldet in NIRE_CommentsDialog.c:298 einen abweichenden Override-Parameternamen. OnMenuUpdate verwendet jetzt tDelta statt timeSlice, einschließlich des super-Aufrufs. Der installierte Vanilla-Menüprototyp wurde mit Reforge abgeglichen. Enfusion-Strukturvalidierung bestanden; Paket-Build weiterhin fehlgeschlagen (4294967295, nur Steam-Initialisierung). Das gelesene Workbench-Log enthält weiterhin den vorherigen fehlerhaften Reload; kein erfolgreicher Compilerlauf nach dieser Korrektur belegt.

Die übrigen gemeldeten Profil-, Fahrzeug-, Fraktions- und NET-API-Fehler sind durch diese Signaturkorrektur nicht behoben. Insbesondere ist die zuvor ergänzte Metadatenvererbung für Fraktionsattribute weiterhin nicht erfolgreich zur Laufzeit bestätigt. Menüregistrierung bleibt separat blockiert. Nächster Schritt: Scripts in der laufenden Workbench neu laden und den ersten danach auftretenden Compilerfehler beziehungsweise den erfolgreichen Abschluss prüfen. Ingame, Multiplayer und Join-in-Progress bleiben ungeprüft.

## Gemeinsame GM-Kommentare — 2026-10-16

- Benutzer hat die erneute Einreichung der Menüergänzung ausdrücklich freigegeben. Zweiter Enfusion-MCP-Schreibversuch trotzdem automatisch abgelehnt: möglicher Verlust der 59 Vanilla-Presets. Der vorab geprüfte vollständige Erhalt des bisherigen Dateiinhalts wurde nicht als tatsächlicher Engine-Merge-Nachweis anerkannt. Aktive Menüdatei danach unverändert zurückgelesen. Keine Umgehung; weitere Benutzerfreigabe für denselben Schritt nicht erforderlich. Funktion bleibt bis zu einem belegten sicheren Menü-Merge blockiert.

- Neuer Benutzerauftrag: Kommentare direkt über „Kommentar platzieren“ im bestehenden Rechtsklickmenü anlegen. „Kommentarliste“ öffnet eine Mikes-UI-Liste mit Ersteller, Standort und Priorität; ausdrücklich keine Taste.
- NIRE-Kommentar-Komponente, eigenes geometriefreies repliziertes Prefab, Kontextaktionen und gemeinsamer Mikes-UI-Dialog vorbereitet. Jeder berechtigte GM/Admin kann Kommentare anderer Ersteller nach Bestätigung löschen und die GM-Kamera zur Position bewegen.
- Serverseitige Rechte-, Eingabe-, Mengen- und Ratenprüfung; native Löschschutzmechanismen bleiben erhalten. 128 Kommentare, 240 Zeichen, drei Prioritäten. Darstellung nur im berechtigten Editor vorgesehen; keine zugesagte Netzwerk-Geheimhaltung und keine zusätzliche Persistenz über Serverneustarts.
- Noch nicht benutzbar: Automatische Prüfung lehnt die Ergänzung von Configs/System/chimeraMenus.conf wegen befürchtetem Verlust der 59 Vanilla-Menüs ab. Aktive Menüdatei nachweislich unverändert. Docs/Comments-menu-registration.patch enthält nur den nicht angewendeten Vorschlag für das neue Preset; kein anderer Schreibweg verwendet.
- Reforge-Merge-Vorschau für diese lokale Datei nicht möglich: Projekt nicht als Root indiziert. Angefragtes früheres Laufzeitlog nicht mehr vorhanden. Kein neuer Merge-Erhalt nachgewiesen.
- Enfusion-Strukturprüfung bestanden; MUI_Button-Indexwarnung bleibt. Paket-Build weiterhin fehlgeschlagen (4294967295); NET API nicht erreichbar. Regression ergänzt, nicht ausgeführt; neue Menüprüfung bleibt bis Registrierung erwartbar offen.
- Bedienung, Grenzen und vollständige Abnahme in Docs/Comments.md. Kompilierung, GUI, GM-/Spielersichtbarkeit, Rechteentzug, gemeinsames Löschen, Entfernungssynchronisierung, Dedicated Server und Join-in-Progress ungeprüft.

## Eigener Spieler und Fraktionsattribute — 2026-10-16

- Benutzerscreenshot bestätigt: Cursorhinweis erscheint, meldet vor eigenem Spieler jedoch keine freie Sichtlinie.
- Ausschluss des anfragenden GM aus der Beobachterprüfung entfernt; sein lebender gesteuerter Charakter zählt nun ebenfalls. Unnötigen ID-Parameter und einzigen Aufrufer angepasst.
- An beiden modifizierten Vanilla-Fraktionsattributen InheritedAttribute() ergänzt, damit Container-Metadaten erhalten bleiben. Regression prüft beide Instanzen aus Edit.conf. Keine Config-Liste ersetzt.
- Weitere Profil-/Fahrzeugmeldungen separat eingeordnet; weder Profil noch Vanilla-Fahrzeuge geändert. Ursachen nicht vollständig nachgewiesen.
- Game-Kompilierung der vorherigen Fassung in Sitzung 18:07:41 protokolliert. Neue Korrekturen noch nicht kompiliert oder im Spiel bestätigt. Enfusion-Strukturprüfung nach Metadatenänderung bestanden; Paket-Build fehlgeschlagen (4294967295).
- Reproduktion für Sichtprüfung des eigenen Spielers in modplan.md ergänzt. Regression, Trace-Verhalten, Multiplayer, Dedicated Server und Join-in-Progress bleiben offen.

## Cursorhinweis zur GM-Platzierung — 2026-10-16

- Fehlerhafte FrameWidgetSlot-Offsets korrigiert: Hinweis hatte Breite null, Statuszeile negative Höhe. Neue Maße: 620 × 84, Statuszeile 28 hoch.
- Hinweis im bestehenden ausblendbaren GM-Menü eingebunden. Er folgt dem nativen GM-Cursor mit DPI-unabhängigem Abstand und weicht an Bildschirmrändern aus.
- Bestätigte freie Sicht zeigt orange „Platzierung kann gesehen werden: %1 Spieler“ sowie die vorhandenen Spielernamen.
- Regression um Cursorposition, Bildschirmränder und positive Widgetmaße bei Menüeinbindung ergänzt; Ausführung ausstehend.
- Installierte Reforge-Builds und Signaturen geprüft. Enfusion-Strukturvalidierung bestanden, bekannte MUI_Button-Indexwarnungen bleiben.
- Workbench-Liveprüfung blockiert: Mikes-UI-Abhängigkeit B3F91C6A4E275D08 nicht geladen; EMCP_WB_Ping nicht verfügbar. Temporäre MCP-Handler entfernt.
- Finaler Paket-Build fehlgeschlagen (4294967295, nur Steam-Initialisierung). Neue Scriptkompilierung, Ingame-Anzeige, echter GM-RPC, physische Sichtlinien, Controller/UI-Skalierung, Dedicated Server und Join-in-Progress ungeprüft.

## Benutzerabnahme und Abschluss — 2026-10-13

- Benutzer bestätigt: Alle Funktionen arbeiten einwandfrei, außer dem Game-Master-Sichtlinienhinweis während der Platzierung; dieser wird nicht angezeigt.
- Die bisher ausstehende Benutzerabnahme der Plus-Korrektur und der kleineren Mengenbuttons ist damit erledigt. Frühere Fehlermeldungen und offene Abnahmen in den folgenden Abschnitten beschreiben den damaligen Stand.
- Der fehlende Sichtlinienhinweis bleibt als offener Fehler dokumentiert. Seine Korrektur wurde ausdrücklich auf später verschoben.
- modplan.md, changelog.md und agents.md auf diesen Abschluss abgestimmt. Keine weitere Umsetzung oder Workbench-Aktion bei dieser Dokumentationspflege.
- Die allgemeine Benutzerbestätigung ersetzt keine gesonderten Dedicated-Server-, Join-in-Progress- oder Sonderfalltests. Physischer Sichtlinientest weiterhin offen; letzter Regressionstest 19:38:29 mit 0 Fehlern. Kein erfolgreicher Paket-Build belegt.


## Sichtlinienhinweis bei GM-Platzierung — 2026-10-13

- Implementierter, laut abschließendem Benutzertest jedoch nicht angezeigter klickdurchlässiger Hinweis während der Vorschau; freie geometrische Sichtlinie genügt, Blickrichtung zählt nicht.
- Serverseitige Prüfung der aktuell gesteuerten Spielercharaktere gegen sechs Vorschau-Bounds-Punkte; Rückmeldung mit Spieleranzahl und Namen nur an den GM.
- Unbekannte/unvollständige Ergebnisse werden nicht als verdeckt angezeigt. Abfragerate begrenzt; alte Antworten nach Bewegung oder Abbruch verworfen.
- Vorhandene Platzierungslogik bleibt erhalten; kein Platzierungsverbot und keine neue Eigenschaftenseite.
- Finale Kompilierung ohne NIRE-Scriptfehler; Regression 19:38:29: 0 Fehler einschließlich neuer Eingabe-/Transformationsprüfungen und ladbarem Hinweislayout.
- Physischer Mauertest nicht abgenommen: Mauer im Editor nicht erzeugbar; Workbench stürzte beim Testspiel um 19:32:44 ab. Finale Regression weist Laufzeit-Trace ausdrücklich als übersprungen aus.
- Strukturvalidierung bestanden. Paket-Build weiterhin fehlgeschlagen (4294967295).
- Ingame-Anzeige, echte Spieler/RPC, geometrische Sonderfälle, Third Person, Fahrzeuge, Dedicated Server und Join-in-Progress ungeprüft. Geometrischer Hinweis ist keine vollständige Sichtgarantie für Rauch, Nebel, Dunkelheit oder transparente Materialien.
- Auf Benutzerwunsch abgeschlossen; keine weiteren Spielstarts, keine Veröffentlichung und kein Commit.

## Halloween und Vanilla-Inventar — 2026-10-13

### Geändert

- Teleportdialog mit schwarzem Mikes-UI-Theme, orangefarbener Trennlinie und gezeichnetem Halloween-Kürbis. Das Theme gilt nur für diesen Dialog.
- Inventar bearbeiten öffnet jetzt das originale Vanilla-Inventarlayout für den ausgewählten Spieler einschließlich Charaktermodell. Der erste Mikes-UI-Dialog mit zwei Listen ist abgelöst.
- Mengenbuttons für Medizin, Munitionsartikel und Granaten; keine Schusswaffen. Ein Klick verändert ein reales Stück.
- Item hinzufügen öffnet einen Mikes-UI-Browser mit sechs Arsenal-Kategorien, Suchbegriffen, Fraktionsfilter, nativer Itemvorschau und Anzahl 1–50 nach den relevanten Inventory-Boxes-Mustern.
- Item entfernen erhält eine zweite Bestätigung einschließlich Inhalt; keine gewöhnlichen Besitzeraktionen für fremde Inventaränderungen.
- Mehrere Items werden einzeln eingefügt; zwischen Transaktionen werden Rechte, Charakter und Kapazität erneut geprüft. Bei Teilfehlern bleiben bereits hinzugefügte Items erhalten.

### Korrigiert

- Fehlende Mengenbuttons: Die äußere Vanilla-SizeLayout-Wurzel erlaubt nur ein Kind. Die zusätzlichen Buttons werden nun am vorhandenen Overlay0 erstellt und bei Sichtbarkeits-/Slotwechsel aktualisiert.
- Plus dupliziert ein serverseitig geprüftes, eigenes Verbrauchsobjekt ohne zusätzliche Katalogpflicht für dessen tatsächliche Loadout-Variante. Itembrowser-Spawns behalten die aktive ITEM-Katalogprüfung.
- Plus bevorzugt den ursprünglichen Container; Fehler erscheinen zusätzlich als Hinweis.
- Buttons auf Benutzerwunsch von 60 × 26 auf 40 × 18 verkleinert; Schrift 16 statt 22.

### Geprüft und offen

- Benutzer bestätigt funktionierenden Teleport und geöffnete Vanilla-Inventaransicht mit Charaktermodell. Minus wurde als funktionierend bestätigt; Plus war vor der letzten Korrektur ohne Wirkung.
- Finale Workbench-Sitzung logs_2026-10-13_18-56-21 kompiliert ohne NIRE-Scriptfehler. Regressionstest 18:56:43: 0 Fehler; echte Vanilla-Slot-Einbindung und alle 59 Vanilla-Menüs bei insgesamt 63 Presets geprüft.
- Transaktionstest 18:57:19–18:57:20: Medizin, Magazin und Granate erlaubt, M16 ausgeschlossen; drei Medizinartikel einschließlich Duplikaten eines eigenen Artikels eingefügt, wieder entfernt und ursprüngliche Inventaranzahl hergestellt.
- Der erste Sammelcallback-Test lief in ein Timeout und wurde nicht als bestanden gewertet. Die finale Implementierung verwendet geprüfte einzelne Transaktionen.
- Strukturvalidierung bestanden; MUI_Button bleibt außerhalb des statischen API-Index.
- Finaler Paket-Build weiterhin fehlgeschlagen (4294967295), nur Steam-Initialisierung in der Ausgabe.
- Reparierter Plus-Klick und kleinere Darstellung beim Benutzer, entfernte echte Spieler über GM-RPC, Ausrüstung/Container, fremde Inventarmods, Dedicated Server und Join-in-Progress benötigen weitere Abnahme. Sprachverknüpfung und übrige Vanilla-Logdiagnose bleiben offen.

## Korrektur und Inventareditor — 2026-10-13

### Korrigiert

- Fehlende Teleport-Menüregistrierung behoben: Config verwendet die tatsächliche Vanilla-Menülisten-GUID C747AFB6B750CE9A und wird über die kanonische MenuManagerSettings-Referenz geladen.
- MUI_SampleMenu registriert, ohne Mikes-UI selbst zu ändern. Tatsächlich gemergte Menüliste erhält alle 59 Vanilla-Presets und ergänzt insgesamt drei Presets.
- Fehlgeschlagene Dialogöffnung zeigt jetzt eine Meldung, statt ohne Rückmeldung zu bleiben.
- Kontextaktionsliste ergänzt Teleport und Inventareditor jeweils ohne doppelte Einträge; bestehende Vanilla-Aktionen bleiben erhalten.

### Hinzugefügt

- Inventar bearbeiten im Spieler-Rechtsklickmenü: Mikes-UI-Dialog mit aktuellem Inventar, durchsuchbarem ITEM-Katalog und Einzelgegenständen zum Hinzufügen.
- Entfernen mit ausdrücklicher Bestätigung einschließlich Containerinhalt. Kein automatischer Ersatz belegter Ausrüstung.
- Serverprüfungen für GM-Rechte, Charakterwechsel, aktiven Gegenstandskatalog, tatsächliche Inventarkomponente, Eigentum entlang der Slot-Hierarchie und bestehende Locks/Entfernungsschutzmechanismen.
- Asynchrone Vanilla-Inventartransaktionen, eine ausstehende Änderung je GM-Komponente und anschließende serverseitige Inventaraufnahme. Ergebniscode wird auf dem anzeigenden Client in Text umgesetzt.
- Erweiterte Regressionstests sowie separater Inventartransaktionstest mit temporärem Testcharakter und automatischer Bereinigung.

### Geprüft

- Game- und WorkbenchGame-Scripts kompilieren im finalen Prüfstand; keine fehlenden NIRE-/MUI-Preset-Meldungen nach Menükorrektur.
- Laufzeitvergleich: 62 Presets, kein fehlender Vanilla-Preset-Name, Teleport- und Inventardialog gemountet.
- Workbench-Regressionstest 17:39:35: 0 Fehler. Live-Rollenprüfung mangels lokalem Server-Spieler übersprungen.
- Inventartransaktionstest 17:30:29: Medizinmaterial zum Testcharakter hinzugefügt, Eigentum geprüft, wieder entfernt; ursprüngliche Inventaranzahl wiederhergestellt. Testcharakter bereinigt.
- Enfusion-Strukturvalidierung bestanden; Hinweise auf MUI_Button außerhalb des statischen API-Index.

### Offen

- Vollständiger Paket-Build weiterhin fehlgeschlagen (4294967295). Workbench-Tests bestätigen keinen fertigen Paket-Build.
- Echte Spieler über den vollständigen GM-RPC-Pfad, Waffen/Ausrüstung, gefüllte Container, Respawn-Rennen, zweiter Client, Dedicated Server und Join-in-Progress ungeprüft.
- Visuelle Dialogdarstellung und freie Teleportwahl einschließlich Kartenansicht weiterhin nicht vollständig abgenommen.
- Mod-Gegenstände benötigen aktive ITEM-Katalogregistrierung und Replikation. Änderungen betreffen das aktuelle Charakterinventar; kein dauerhaftes Respawn-Loadout.
- Neue deutsche Menütexte noch nicht mit der vorhandenen mehrsprachigen Stringtable verknüpft.
- Andere Benutzer-Logmeldungen zu Fahrzeugen, Vanilla-Fraktionsattributen, Toolbar-Textur und UserSettings bleiben separat offen.

## Unreleased — 2026-10-13

### Teleportänderung

- Teleportdialog auf Mikes-UI umgestellt; Addon-Abhängigkeit B3F91C6A4E275D08 registriert.
- Zwei gleich breite Spalten mit dünner mittiger Linie; links Eigene Gruppe, Alle Spieler und Freier Teleport, rechts die jeweilige Spielerliste.
- Alle Spieler zeigt die Fraktion des angeklickten Spielers. Gruppen- und Fraktionszugehörigkeit werden serverseitig erneut geprüft.
- Freie Zielwahl schließt den Dialog und nutzt den nächsten GM-Linksklick. Serverseitige Rechte-, Charakter- und Koordinatenprüfung sowie Suche nach freiem Geländeplatz ergänzt.
- Rechtsklick, Fokusverlust und Entfernen der GM-UI brechen freie Zielwahl ab. Ein 200-ms-Fenster verhindert Zielwahl durch den Schließklick.
- Regressionstest um ungültige Eingaben, Abbruch und Schutz vor dem Schließklick erweitert; neuer reproduzierbarer Ingame-Test in modplan.md.

### Prüfung und offene Punkte

- Enfusion-Strukturvalidierung bestanden; MUI_Button ist nicht im API-Index bekannt.
- CLI-Paket-Build fehlgeschlagen (4294967295), keine eindeutige Ursache aus der Ausgabe ableitbar.
- Workbench auf Benutzerauftrag neu gestartet. Neue Sitzung logs_2026-10-13_16-38-03 lädt das installierte Workshop-Paket MikesUI; Game-Scripts kompilieren ohne gemeldete Scriptfehler.
- GUI meldet fehlende Presets MUI_SampleMenu und NIRE_TeleportPlayer. Neue Menüregistrierung und tatsächlicher Merge-Erhalt bleiben ungeprüft.
- Enfusion-Workbench-Ressourcenabfrage nach dem Neustart ohne Antwort abgebrochen.
- Neue Regressionstests nicht ausgeführt. Dialogdarstellung, freie Zielwahl einschließlich Kartenansicht, Dedicated Server, zweiter Client und Join-in-Progress bleiben ungeprüft. Frühere Ingame-Abnahme gilt weiterhin ausschließlich für den vorherigen Stand.


## Unreleased — 2026-10-12

### Hinzugefügt

- Addon-Projekt und fünf Eigenschaften im vorhandenen GM-Fenster: Unsichtbarkeit, Unverwundbarkeit, Fraktion, Gruppenformation und zusätzliche Spielerqualifikation.
- Replizierte Zusatzrollen Logistiker, Sanitäter und Instandsetzer über die Vanilla-HasRole-Prüfung.
- Teleportdialog mit Gruppenmitgliedern; Gruppenführer und erkannte Truppführer in goldener Schrift. Serverseitige Rechte-, Gruppen-, Lebens- und Positionsprüfung.
- Workbench-Regressionstest und dokumentierte Ingame-Abnahme.

### Korrigiert

- Unsichtbarkeit ergänzt um serverseitige Deaktivierung der Wahrnehmbarkeitskomponente sowie Filter für gespeicherte KI-Kampfziele, Gruppenwissen und zuordenbare Schussmeldungen.
- Teleportaktion wird nach Aufbau der Vanilla-Kontextaktionsliste beim ersten Lesen angehängt. Der Eintrag setzt keine Gruppe mit mehreren Spielern mehr voraus.
- Spielerfraktionswechsel ergänzt um Vanilla-Spielerzuordnung und Editor-UI-Aktualisierung.
- Compile-Fehler in NIRE_AIInvisibility.c behoben: IsEnemyKnown verwendet den erforderlichen Parameternamen ent.

### Entfernt

- Stance-Eigenschaft und zugehörige Umsetzung auf Benutzerwunsch.

### Prüfung

- Neuer Workbench-Start 22:14:40: Game-Scripts kompilieren, Enfusion-Net-API antwortet.
- Regressionstest 22:14:54: 0 Fehler. Vanilla-Eigenschaften bleiben erhalten; Aktionsressource und beide Teleportlayouts sind ladbar.
- Live-Rollenprüfung mangels lokalem Server-Spieler übersprungen.
- Benutzer bestätigt nach seinen Ingame-Tests: Alle getesteten Funktionen arbeiten ohne Probleme, einschließlich KI-Unsichtbarkeit und Rechtsklick-Teleport. Dedicated Server, zweiter Client und Join-in-Progress sind nicht separat belegt.
- Verbleibender Benutzer-Log: unbekanntes Profilmodul RAMI_UISettingsModule; unbekannte Felder in Vanilla-Fahrzeugprefabs; Meldungen zur Toolbar-Map-Textur; unbekannte Vanilla-Fraktionsattributklassen beim Laden von Edit.conf. Die beiden Klassen existieren in den installierten Vanilla-Scripts; die Ursache der Lade-/Registrierungsmeldung ist noch nicht geklärt.
- CLI-Paket-Build zuvor wegen nicht aufgelöster Basisabhängigkeit fehlgeschlagen. Kein erfolgreicher vollständiger Paket-Build zugesagt.

### Mehrsprachige Tabelle

- Stringtable Language/NIRE_AdvancedGM.st mit 34 Einträgen und 442 Übersetzungen in allen 13 installierten Reforger-Sprachen hinterlegt.
- 13 zugehörige Laufzeitdateien, Ressourcenmetadaten und PC-Projektregistrierung hinzugefügt.
- Eindeutiger Schlüsselpräfix NIREAGM-; deutsche Texte enthalten normale Umlaute und der Unsichtbarkeitstext berücksichtigt KI-Zielerfassung.
- Statische Prüfung: vollständige Sprachfelder, eindeutige IDs, passende Laufzeitreihenfolge, unveränderte %1-Platzhalter und Projektreferenzen.
- Bestehende Menütexte wurden bei dieser Tabellenablage nicht umgestellt. Sprachdarstellung im Spiel und muttersprachliche Qualitätsprüfung stehen aus.

### Tagesabschluss

- modplan.md, agents.md und changelog.md mit heutigem Stand und konkreter Reihenfolge für die Fortsetzung aktualisiert.
- Benutzer bestätigt die getesteten Kernfunktionen als funktionierend; Umfang der Multiplayer-Tests ist nicht separat erfasst.
- Sprachintegration als offen festgehalten: Tabellen vorhanden, Menü- und Scripttexte noch nicht verknüpft. Der neue Sprach-/Projektstand wurde noch nicht in Workbench geprüft.
- Blockierte Hilfetextkorrektur samt bestehender Benutzerfreigabe dokumentiert; Edit.conf und Admin.conf wurden dabei nicht geändert.
- Offene Logdiagnose, Dedicated-Server-/Join-in-Progress-Prüfung und fehlender erfolgreicher Paket-Build dokumentiert.
- Arbeit auf Benutzerwunsch für heute beendet. Dieser Abschluss ändert ausschließlich die Dokumentation.
