#include "../include/Restaurant.hpp"
#include "../include/Customer.hpp"
#include "../include/removeElement.hpp"

#include <iostream>

using namespace std;

Restaurant::Restaurant(int initialTableCount){
  for(int i = 1; i<= initialTableCount; i++){
    tables.push_back(std::make_unique<Table>(i));
  }
}
bool Restaurant::reserveTable(std::shared_ptr<Customer>& ptr){
  for(std::unique_ptr<Table>& table : tables){
    if((*table).getIsAvailable()){
      (*table).reserve();
      activeCustomers.push_back(ptr);
    }
  }
}
void Restaurant::printWaitlist(){
  cout<<"The following people are waiting for a table: "<<endl;
  for(auto cust : waitlist){
    std::shared_ptr<Customer> customerPtr;
    customerPtr = cust.lock();
  if(customerPtr){
    std::cout<<(*customerPtr).getName()<<std::endl;
  }
  }
}

void Restaurant::releaseTable(int tableNumber){
  for(std::unique_ptr<Table>& tb : tables){
      if((*tb).getNumber()==tableNumber){
        if((*tb).getIsAvailable()){
          (*tb).release();
          notifyWaitList();
        }
      }
  }
}
void Restaurant::notifyWaitList(){
  if(waitlist.size()!=0){
    std::shared_ptr<Customer> customer;
    customer = waitlist[0].lock();
    if(customer){
      std::cout<<"Alright!"<<endl;
      reserveTable(customer);
      removeElement(waitlist, customer);
    }
  }
}
