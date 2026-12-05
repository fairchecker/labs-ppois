cmake_minimum_required(VERSION 3.21)

project(museum
    VERSION 1.0.0
    DESCRIPTION "Museum management system (large-scale OOP)"
    LANGUAGES CXX
)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/../cmake")
include(Common)
include(Coverage)
include(Testing)

enable_testing()

add_library(museum_lib STATIC
    src/access_card.cpp
    src/access_log.cpp
    src/address.cpp
    src/alarm_system.cpp
    src/artifact.cpp
    src/audio_guide.cpp
    src/book.cpp
    src/budget.cpp
    src/cafe.cpp
    src/climate_log.cpp
    src/condition_report.cpp
    src/curator.cpp
    src/department.cpp
    src/donation.cpp
    src/employee.cpp
    src/event.cpp
    src/exhibit.cpp
    src/exhibition.cpp
    src/expense.cpp
    src/feedback_board.cpp
    src/fossil.cpp
    src/grant.cpp
    src/guide.cpp
    src/incident.cpp
    src/insurance_policy.cpp
    src/invoice.cpp
    src/jewelry.cpp
    src/library.cpp
    src/loan_agreement.cpp
    src/manuscript.cpp
    src/membership.cpp
    src/museum.cpp
    src/museum_shop.cpp
    src/painting.cpp
    src/parking_lot.cpp
    src/person.cpp
    src/publication.cpp
    src/research_project.cpp
    src/researcher.cpp
    src/restoration_lab.cpp
    src/restoration_material.cpp
    src/restoration_task.cpp
    src/restorer.cpp
    src/sculpture.cpp
    src/security_camera.cpp
    src/security_system.cpp
    src/shop_item.cpp
    src/showcase.cpp
    src/storage_room.cpp
    src/textile.cpp
    src/ticket.cpp
    src/ticket_office.cpp
    src/tour.cpp
    src/tour_booking.cpp
    src/visitor.cpp
    src/visitor_feedback.cpp
    src/visitor_group.cpp
    src/weapon.cpp
    src/cli/console_app.cpp
)
add_library(ppois::museum ALIAS museum_lib)

target_include_directories(museum_lib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
ppois_set_cxx_standard(museum_lib)
ppois_enable_warnings(museum_lib)

add_executable(museum src/main.cpp)
target_link_libraries(museum PRIVATE ppois::museum)
ppois_set_cxx_standard(museum)
ppois_enable_warnings(museum)

if(BUILD_TESTING)
    ppois_setup_googletest()

    add_executable(test_museum
        tests/test_people.cpp
        tests/test_collection.cpp
        tests/test_exhibitions.cpp
        tests/test_finance.cpp
        tests/test_research.cpp
        tests/test_security.cpp
        tests/test_museum.cpp
        tests/test_cli.cpp
    )
    target_link_libraries(test_museum PRIVATE museum_lib)
    ppois_set_cxx_standard(test_museum)
    ppois_enable_warnings(test_museum)
    ppois_add_googletest(test_museum)

    ppois_enable_coverage(test_museum museum_lib
        src/access_card.cpp
        src/access_log.cpp
        src/address.cpp
        src/alarm_system.cpp
        src/artifact.cpp
        src/audio_guide.cpp
        src/book.cpp
        src/budget.cpp
        src/cafe.cpp
        src/climate_log.cpp
        src/condition_report.cpp
        src/curator.cpp
        src/department.cpp
        src/donation.cpp
        src/employee.cpp
        src/event.cpp
        src/exhibit.cpp
        src/exhibition.cpp
        src/expense.cpp
        src/feedback_board.cpp
        src/fossil.cpp
        src/grant.cpp
        src/guide.cpp
        src/incident.cpp
        src/insurance_policy.cpp
        src/invoice.cpp
        src/jewelry.cpp
        src/library.cpp
        src/loan_agreement.cpp
        src/manuscript.cpp
        src/membership.cpp
        src/museum.cpp
        src/museum_shop.cpp
        src/painting.cpp
        src/parking_lot.cpp
        src/person.cpp
        src/publication.cpp
        src/research_project.cpp
        src/researcher.cpp
        src/restoration_lab.cpp
        src/restoration_material.cpp
        src/restoration_task.cpp
        src/restorer.cpp
        src/sculpture.cpp
        src/security_camera.cpp
        src/security_system.cpp
        src/shop_item.cpp
        src/showcase.cpp
        src/storage_room.cpp
        src/textile.cpp
        src/ticket.cpp
        src/ticket_office.cpp
        src/tour.cpp
        src/tour_booking.cpp
        src/visitor.cpp
        src/visitor_feedback.cpp
        src/visitor_group.cpp
        src/weapon.cpp
        src/cli/console_app.cpp
    )
endif()
