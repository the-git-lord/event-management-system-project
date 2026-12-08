#ifndef INPUT
#define INPUT

// class UserInput {

// };

class EventEditInput {
private:
	void setName(Event& event);
	void setType(Event& event);
	void setCapacity(Event& event);
	bool setStartTime(Event& event);
	bool setEndTime(Event& event);
	void setLocation(Event& event);
public:
	static Event* selectEvent(std::vector<Event>& EventVector);
	static void createEvent(std::vector<Event>& EventVector);
	static void chooseEventToEdit(std::vector<Event>& EventVector);
	static void editEvent(Event& event);
};

#endif
