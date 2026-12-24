OOP1 | Digger - Semester Project
===============================

Students
--------
Elyasaf Tsubara
Netanel Markovsky

Overview
--------
Collect all diamonds in each mine, avoid monsters and use a limited number
of rock breaks. Each diamond gives 15 points. Finishing a level gives 20
more points. The player starts with three lives.

Open this folder in Visual Studio 2026 with C++ and CMake installed.
Use SFML 3.1.0 matching the compiler and architecture (x64). The default
Windows path is C:/SFML/SFML-3.1.0. If needed, set the SFML_LOCATION cache
variable to the installation folder. Select the x64-Debug or x64-Release
preset, build oop1_project and run the executable. CMake copies resources
and the Windows DLLs to the build output.

Click menu buttons or use Up, Down and Enter. Hold an arrow key to move.
Release to stop. Escape pauses or resumes play. Losing focus pauses play.
Use the pause menu to return home. After a win or loss, choose Play again
or Back to menu.

Files
-----
Each named class group below has a header in include and a source in src.
main.cpp                 Starts the game and locates its resource directory.
Controller               Window, events, clock and transitions between screens.
Menu                     Menu, instructions, pause and result screens.
Resources                Shared sprite atlas, font and six sound effects.
StatusBar                Level, score, lives, rock quota, gems and time.
LevelLoader              Playlist and rectangular board input.
GameObject               Position, symbol, cell and collision rectangle.
MovingObject             Time-based movement, direction and position reset.
Player                   Arrow input, lives, score and rock allowance.
Monster                  Random, chasing and diamond guard behavior.
StaticObject             Walls, breakable rocks and collectible diamonds.
Gift                     Life, rock allowance and time bonuses.
Board                    Level creation, updates, collisions and results.
Navigation.cpp           Board pathfinding and guard assignments.
BoardDraw.cpp            Board rendering at a uniform scale.
resources/levels.txt     Ordered list of boards with rock and time limits.
resources/levels/*.txt   Gallery, Crossroads and Vault game boards.
resources/*.ogg          Gem, rock, gift, damage, level clear and menu sounds.
resources/*.png          Shared artwork from our exercise 4 editor.
resources/*.ttf          DejaVu Sans, with terms in FONT_LICENSE.txt.
CMakeLists.txt files, CMakePresets.json and cmake/ configure the course build,
resource copying, compiler options and ZIP targets.

Main data structures
--------------------
LevelData stores the original rows, quota and seconds for a full reload.
Board owns one Player, a vector of uniquely owned monsters and a row-major
vector of uniquely owned static objects. Empty slots are null. A hash map
links each guarded diamond index to a single live guard. Board clears this
map before removing monsters and removes an assignment on diamond pickup.
Effects are queued until the controller plays them.

Algorithms
----------
The simulation uses 120 updates per second. At most 0.25 seconds of stalled
frame time are processed at once. Positions use 48-pixel cells. Speeds in
pixels per second are 180 for the player, 90 for random monsters, 96 for
chasers and 80 for guards. This leaves room to escape. Turns happen at cell
centers. Reversing is immediate. Rectangles detect contact, and the next
cell is checked before a moving object enters it.
A random monster avoids immediate reversal unless trapped. Breadth-first
search uses a queue and a visited array to find the first step of a shortest
route. A chaser follows the player or wanders if the route is blocked. A
guard patrols near a reachable unclaimed diamond and seeks a new one after
collection. When none is available it wanders. Monster types are randomized
when a board is built.

Design and interaction
----------------------
Controller delegates level input to LevelLoader and gameplay to Board.
MovingObject asks each subclass for a direction. Board uses the virtual
blocks and onTouch methods to handle static objects. Gift delegates its
individual bonus to apply. Only the player collects items. A monster hit
costs one life and resets moving positions while keeping the timer, score
and current board. Timeout costs a life and rebuilds the original level,
keeping score and remaining lives. A new game resets all progress.

Known bugs
----------
No known failing gameplay checks. The interactive window and audio output
still require a local Windows run.

Notes
-----
To add a level, save Board.txt in the exercise 4 editor. Copy it under
resources/levels with a unique name and add one line to resources/levels.txt.
For example, a line for an extra timed map could be
levels/extra.txt 3 90
Use zero seconds for an untimed board. The board starts with rows and columns
followed by exactly that many rows. Preserve spaces. Symbols are / for the
player, ! for a monster, D for a diamond, # for a wall, @ for a rock and +
for a gift. Include one player and at least one reachable diamond.
Gifts cycle in reading order through one added life, two extra rock breaks
and 15 extra seconds. Untimed maps omit the time gift.

Sources
-------
Course starter project, submitted class diagram and exercise 4 materials.
SFML 3.1.0 https://www.sfml-dev.org/
DejaVu Sans https://dejavu-fonts.github.io/
Sound effects generated using OpenAI Sound and compressed to Ogg Vorbis.
Implementation and checks assisted by OpenAI Codex.
