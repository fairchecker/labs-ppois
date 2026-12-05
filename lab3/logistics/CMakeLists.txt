cmake_minimum_required(VERSION 3.21)

project(logistics
    VERSION 1.0.0
    DESCRIPTION "Transport and logistics management system (large-scale OOP)"
    LANGUAGES CXX
)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/../cmake")
include(Common)
include(Coverage)
include(Testing)

enable_testing()

set(LOGISTICS_DOMAIN_SOURCES
    src/exceptions.cpp
    src/geo.cpp
    src/cargo.cpp
    src/clients.cpp
    src/orders.cpp
    src/tracking.cpp
    src/warehouse.cpp
    src/finance.cpp
    src/services.cpp
    src/vehicles.cpp
    src/people.cpp
    src/company.cpp
)

add_library(logistics_lib STATIC
    src/accountant.cpp
    src/address.cpp
    src/bulk_order.cpp
    src/cargo.cpp
    src/cargo_manifest.cpp
    src/cargo_overweight_exception.cpp
    src/claim.cpp
    src/client.cpp
    src/company_finance.cpp
    src/customer_feedback.cpp
    src/delivery_slot.cpp
    src/dispatcher.cpp
    src/driver.cpp
    src/driver_not_available_exception.cpp
    src/driving_license.cpp
    src/employee.cpp
    src/express_order.cpp
    src/fragile_cargo.cpp
    src/fuel_record.cpp
    src/geo_point.cpp
    src/hr_manager.cpp
    src/hazardous_cargo.cpp
    src/incident_report.cpp
    src/insufficient_funds_exception.cpp
    src/insurance_claim_exception.cpp
    src/insurance_policy.cpp
    src/invalid_cargo_exception.cpp
    src/invalid_client_exception.cpp
    src/invalid_license_exception.cpp
    src/invalid_order_exception.cpp
    src/invalid_payment_exception.cpp
    src/invalid_route_exception.cpp
    src/invalid_shipment_exception.cpp
    src/invalid_tariff_exception.cpp
    src/invalid_vehicle_exception.cpp
    src/inventory_record.cpp
    src/invoice.cpp
    src/logistics_manager.cpp
    src/loyalty_program.cpp
    src/maintenance_record.cpp
    src/mechanic.cpp
    src/notification.cpp
    src/order.cpp
    src/order_not_found_exception.cpp
    src/order_registry.cpp
    src/oversized_cargo.cpp
    src/packaging.cpp
    src/payment.cpp
    src/perishable_cargo.cpp
    src/person.cpp
    src/pricing_engine.cpp
    src/rack.cpp
    src/refrigerated_truck.cpp
    src/route.cpp
    src/route_planner.cpp
    src/route_segment.cpp
    src/salary.cpp
    src/service_quality_monitor.cpp
    src/shipment.cpp
    src/storage_zone.cpp
    src/tariff.cpp
    src/tax_calculator.cpp
    src/track_point.cpp
    src/tracking_exception.cpp
    src/tracking_service.cpp
    src/trailer.cpp
    src/transport_company.cpp
    src/transport_exception.cpp
    src/truck.cpp
    src/van.cpp
    src/vehicle.cpp
    src/vehicle_fleet.cpp
    src/vehicle_not_available_exception.cpp
    src/vehicle_overload_exception.cpp
    src/warehouse.cpp
    src/warehouse_capacity_exception.cpp
    src/warehouse_manager.cpp
    src/warehouse_operation.cpp
    src/cli/console_app.cpp
)
add_library(ppois::logistics ALIAS logistics_lib)

target_include_directories(logistics_lib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
ppois_set_cxx_standard(logistics_lib)
ppois_enable_warnings(logistics_lib)

add_executable(logistics src/main.cpp)
target_link_libraries(logistics PRIVATE ppois::logistics)
ppois_set_cxx_standard(logistics)
ppois_enable_warnings(logistics)

if(BUILD_TESTING)
    ppois_setup_googletest()

    add_executable(test_logistics
        tests/test_geo.cpp
        tests/test_cargo.cpp
        tests/test_vehicles.cpp
        tests/test_people.cpp
        tests/test_clients.cpp
        tests/test_orders.cpp
        tests/test_tracking.cpp
        tests/test_warehouse.cpp
        tests/test_finance.cpp
        tests/test_services.cpp
        tests/test_company.cpp
        tests/test_cli.cpp
    )
    target_link_libraries(test_logistics PRIVATE logistics_lib)
    ppois_set_cxx_standard(test_logistics)
    ppois_enable_warnings(test_logistics)
    ppois_add_googletest(test_logistics)

    ppois_enable_coverage(test_logistics logistics_lib
        src/accountant.cpp
        src/address.cpp
        src/bulk_order.cpp
        src/cargo.cpp
        src/cargo_manifest.cpp
        src/cargo_overweight_exception.cpp
        src/claim.cpp
        src/client.cpp
        src/company_finance.cpp
        src/customer_feedback.cpp
        src/delivery_slot.cpp
        src/dispatcher.cpp
        src/driver.cpp
        src/driver_not_available_exception.cpp
        src/driving_license.cpp
        src/employee.cpp
        src/express_order.cpp
        src/fragile_cargo.cpp
        src/fuel_record.cpp
        src/geo_point.cpp
        src/hr_manager.cpp
        src/hazardous_cargo.cpp
        src/incident_report.cpp
        src/insufficient_funds_exception.cpp
        src/insurance_claim_exception.cpp
        src/insurance_policy.cpp
        src/invalid_cargo_exception.cpp
        src/invalid_client_exception.cpp
        src/invalid_license_exception.cpp
        src/invalid_order_exception.cpp
        src/invalid_payment_exception.cpp
        src/invalid_route_exception.cpp
        src/invalid_shipment_exception.cpp
        src/invalid_tariff_exception.cpp
        src/invalid_vehicle_exception.cpp
        src/inventory_record.cpp
        src/invoice.cpp
        src/logistics_manager.cpp
        src/loyalty_program.cpp
        src/maintenance_record.cpp
        src/mechanic.cpp
        src/notification.cpp
        src/order.cpp
        src/order_not_found_exception.cpp
        src/order_registry.cpp
        src/oversized_cargo.cpp
        src/packaging.cpp
        src/payment.cpp
        src/perishable_cargo.cpp
        src/person.cpp
        src/pricing_engine.cpp
        src/rack.cpp
        src/refrigerated_truck.cpp
        src/route.cpp
        src/route_planner.cpp
        src/route_segment.cpp
        src/salary.cpp
        src/service_quality_monitor.cpp
        src/shipment.cpp
        src/storage_zone.cpp
        src/tariff.cpp
        src/tax_calculator.cpp
        src/track_point.cpp
        src/tracking_exception.cpp
        src/tracking_service.cpp
        src/trailer.cpp
        src/transport_company.cpp
        src/transport_exception.cpp
        src/truck.cpp
        src/van.cpp
        src/vehicle.cpp
        src/vehicle_fleet.cpp
        src/vehicle_not_available_exception.cpp
        src/vehicle_overload_exception.cpp
        src/warehouse.cpp
        src/warehouse_capacity_exception.cpp
        src/warehouse_manager.cpp
        src/warehouse_operation.cpp
        src/cli/console_app.cpp
    )
endif()
