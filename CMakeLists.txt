cmake_minimum_required(VERSION 3.20)

project(BubbleShooter)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(BubbleShooter
    src/main.cpp

    src/Board/Board.cpp

    src/Game/GameManager.cpp
    src/Game/Score.cpp

    src/Records/RecordsTable.cpp

    src/Save/SaveManager.cpp

    src/shooter/cannon/Shooter.cpp
    src/shooter/projectile/Projectile.cpp
    src/shooter/trajectory/Trajectory.cpp
)

target_include_directories(BubbleShooter PRIVATE
    src/Board
    src/Game
    src/Records
    src/Save
    src/shooter/cannon
    src/shooter/projectile
    src/shooter/trajectory
)
