#pragma once

#include <iostream>
#include <string>
#include <memory>

//using namespace std;

namespace FACTORY
{
// Product interface
class Vehicle
{
  const std::string type;
  public:
  Vehicle(const std::string& type) : type(type) {}
    virtual void printVehicle() const = 0;
    virtual ~Vehicle() {}
    std::string getType() const
    {
      return type;
    }
};

// Concrete products
class TwoWheel : public Vehicle
{
  public:
    TwoWheel() : Vehicle("2-wheel") {}
    void printVehicle() const override
    {
      std::cout << "I am TWO wheeler." << std::endl;
    }
};

class FourWheel : public Vehicle
{
  public:
    FourWheel() : Vehicle("4-wheel") {}
    void printVehicle() const override
    {
      std::cout << "I am FOUR wheeler." << std::endl;
    }
};

// Creator (factory) interface
class VehicleFactory
{
  public:
    virtual std::unique_ptr<Vehicle> create() = 0;
    virtual ~VehicleFactory() {}
};

// Concrete creators
class TwoWheelFactory : public VehicleFactory
{
  public:
    std::unique_ptr<Vehicle> create() override
    {
      return std::move(std::make_unique<TwoWheel>());
    }
};

class FourWheelFactory : public VehicleFactory
{
  public:
    std::unique_ptr<Vehicle> create() override
    {
      return std::move(std::make_unique<FourWheel>());
    }
};

// Client class
class Client
{
  private:
    std::unique_ptr<Vehicle> vehicle;
  public:
    Client(std::unique_ptr<VehicleFactory> factory)
    {
      vehicle = factory->create();
    }
    std::unique_ptr<Vehicle> getVehicle()
    {
      return std::move(vehicle);
    }
};

std::string test()
{
  //std::unique_ptr<VehicleFactory> twoWheelFactory = std::make_unique<TwoWheelFactory>();
  std::unique_ptr<VehicleFactory> fourWheelFactory = std::make_unique<FourWheelFactory>();
  Client fourWheelClient(std::move(fourWheelFactory));
  auto vehicle = fourWheelClient.getVehicle();
  vehicle->printVehicle();
  return vehicle->getType();
}

}

