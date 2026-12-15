cmake_minimum_required(VERSION 3.20)

project(BubbleShooter
    VERSION 1.0.0
    LANGUAGES CXX
)


add_executable(${PROJECT_NAME}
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



set_target_properties(${PROJECT_NAME} PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)


target_include_directories(${PROJECT_NAME} PRIVATE
    src

    src/Board
    src/Game
    src/Records
    src/Save

    src/shooter/cannon
    src/shooter/projectile
    src/shooter/trajectory
)


if(WIN32)
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        NOMINMAX
        WIN32_LEAN_AND_MEAN
    )
endif()


if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE
        /W4
        /utf-8
        /permissive-
    )

elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(${PROJECT_NAME} PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()
