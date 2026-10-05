<a name="readme-top"></a>

<!-- GENERAL GAME INFO -->
<br />
<div align="center">

  <h2 align="center">Fireboy and Watergirl: The Forest Temple</h2>

  <p align="center">
    Platformer
    <br />
    <strong>Original game : Fireboy and Watergirl: The Forest Temple </strong>
    <a href="https://official-fireboy-watergirl.fandom.com/wiki/Official_Fireboy_%26_Watergirl_Wiki"><strong>General info »</strong></a>
    ·
    <a href="https://www.youtube.com/watch?v=xsZoXxdGgFM"><strong>Youtube video »<strong></a>
    <br />
    <br />
  </p>
</div>



<!-- TABLE OF CONTENTS -->
<details>
  <summary>Table of Contents</summary>
  <ol>
    <li>
      <a href="#about-the-project">About The Project</a>
    </li>
    <li>
      <a href="#my-version">My version</a>
    </li>
    <li>
      <a href="#getting-started">Getting Started</a>
    </li>
    <li><a href="#how-to-play">How To Play</a></li>
    <li><a href="#class-structure">Class structure</a></li>
    <li><a href="#checklist">Checklist</a></li>
    <li><a href="#contact">Contact</a></li>
    <li><a href="#acknowledgments">Acknowledgments</a></li>
  </ol>
</details>



<!-- ABOUT THE PROJECT -->
## About The Project

<img width="801" height="600" alt="image" src="https://github.com/user-attachments/assets/5e90c678-181e-4d4e-ada4-6fc6d61b69fb" />


Here's why I chose this game:

* **Multiple different mechanics:** The game includes switches, moving platforms, colored doors, and dangerous elements like water and lava. These mechanics make each level feel like a puzzle that requires thinking and strategy.

* **Two-player cooperative gameplay:** Each player controls one character and both must work together to finish the level, which encourages teamwork and communication.

* **Puzzle-solving and logic:** Players need to think about timing, movement, and how the environment works to progress — making the game genuinely interesting to recreate.

* **Personal motivation:** I used to play this a lot with my sibling. It brings back good memories and made the whole project more enjoyable to work on.



<p align="right">(<a href="#readme-top">back to top</a>)</p>


## My version

This section gives a clear and detailed overview of which parts of the original game I planned to make.

### The minimum I will most certainly develop:
* Menu, selecting levels and the 2 first levels
* Player movement with collisions 
* Water, lava & green liquid
* Switches, buttons and moving platforms
* Physics platforms hanging from chains
* End doors

### What I will probably make as well:
* 3rd level with wind blowers
* ..

### What I plan to create if I have enough time left:
* Extra levels with included new mechanics like raycasting
* .. 

<p align="right">(<a href="#readme-top">back to top</a>)</p>


<!-- GETTING STARTED -->
## Getting Started
No need to install any libraries, just run the code!

### Prerequisites

This is an example of how to list things you need to use the software and how to install them.
* Visual Studio 2022

### How to run the project

Explain which project (version) must be run.
* no extra steps required

<p align="right">(<a href="#readme-top">back to top</a>)</p>



<!-- HOW TO PLAY -->
# How to play

Guide both Fireboy and Watergirl through the Forest Temple to their matching exit doors simultaneously.
Each character has unique weaknesses - Fireboy dies in water, Watergirl dies in fire, and both die in the green toxic pools.

### Controls

**Fireboy**
* `Arrow Up` - Jump
* `Arrow Left` / `Arrow Right` - Move

**Watergirl**
* `W` - Jump
* `A` / `D` - Move

### Rules
* Fireboy can only enter the **red door**, Watergirl can only enter the **blue door**
* Both players must reach their doors to complete the level
* Fireboy can walk through lava pools safely, Watergirl can walk through water pools safely
* Neither character can survive the **green toxic pools**
* Collect the matching colored gems along the way for bonus points

<p align="right">(<a href="#readme-top">back to top</a>)</p>


<!-- CLASS STRUCTURE -->
## Class structure

### Object composition
Rather than building one giant class that does everything, most classes own their parts through pointers, a "has-a" relationship.

**`GameObject` HAS-A `Sprite*`**  
Instead of inheriting from `Sprite`, every `GameObject` simply owns one. `Player` actually needs *two* sprites, one for the body and one for the separate head animation.

**The manager pyramid works the same way:**
* `Game` owns a `GameManager`
* `GameManager` holds a `LevelManager*`, `MenuManager*`, `Camera*`
* `LevelManager` holds the `Player*`s and everything in a level: buttons, platforms, levers, doors, the cube, chain platforms and lists of pickups and liquids
* `MenuManager` holds all the buttons and sounds
* `FinalDoors` holds two separate `Sprite*`, one per door
* `ChainPlatform` holds its own `Texture*`, bounds, rotation angle, and a 4-point collision polygon that it pushes into the level each frame as it swings

### Inheritance
Two inheritance trees are used:

**1. `Engine → Game`**  
`Game` extends the framework's `BaseGame`, overriding `Update()`, `Draw()`, and the input handlers. The engine runs the loop, `Game` fills in the behavior.

**2. `GameObject` as a shared base**  
`GameObject` is the common base for everything in the game. It provides a sprite, bounds, and virtual `Draw()` / `Update()` that each subclass overrides with its own logic:

| Subclass | What it adds |
|---|---|
| `Player` | movement, animation, sound, alive/grounded state |
| `Button` | pressed state, color, checks both players |
| `Platform` | moves between two points when triggered |
| `Levers` | angle, two collision rects |
| `Liquid` | kills the wrong player on contact |
| `Pickup` | tracks if collected, color, shared counter |
| `LevelButton` | level select, completed flag |
| `PhysicsCube` | exposes a collision polygon |

The base destructor is `virtual` so everything cleans up correctly when deleted through a `GameObject*`.

> **Note:** `MenuButton`, `FinalDoors`, and `ChainPlatform` are intentionally left out of this tree. They're UI/end-sequence/special case objects that don't fit the sprite-driven `GameObject` contract, so forcing them in would just add unnecessary used memory.

The general rule followed here: if something *is a* game object and shares the standard sprite/bounds/draw, it inherits. If it just *uses* something, it owns a pointer to it. Inheritance handles the shared update/draw loop; composition keeps everything else flexible and independent.

<p align="right">(<a href="#readme-top">back to top</a>)</p>


<!-- CHECKLIST -->
## Checklist

- [x] Accept / set up github project
- [x] week 01 topics applied
    - [x] const keyword applied proactively (variables, functions,..)
    - [x] static keyword applied proactively (class variables, static functions,..)
    - [x] object composition (optional)
- [x] week 02 topics applied
- [x] week 03 topics applied
- [x] week 04 topics applied
- [x] week 05 topics applied
- [x] week 06 topics applied
- [x] week 07 topics applied
- [x] week 08 topics applied
- [ ] week 09 topics applied (optional)
- [x] week 10 topics applied (optional)

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- CONTACT -->
## Contact

Your Name - kaat.verheyden@student.howest.be

Project Link: [https://github.com/your_username/repo_name](https://github.com/HowestDAE/gd12-KaatVerheyden/)

<p align="right">(<a href="#readme-top">back to top</a>)</p>


<!-- ACKNOWLEDGMENTS -->
## Acknowledgments

Use this space to list resources you find helpful and would like to give credit to. 

* [Example 1: cpp reference on std::vector](https://en.cppreference.com/w/cpp/container/vector)
* [Sprite Resources](https://www.spriters-resource.com/browser_games/fireboyandwatergirltheforesttemple/)
* [Sprite Resources](https://make.gamefroot.com/games/remix/531696)

<p align="right">(<a href="#readme-top">back to top</a>)</p>

