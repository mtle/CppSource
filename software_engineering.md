# Relationships

## Association
<p>
Association is a relationship between two or more classes where objects interact with each other to perform specific tasks. It represents how objects are connected without necessarily depending on each other for their existence.
</p>

* Association represents a uses-a or works-with relationship between objects.
* Objects involved in an association can exist independently.
* It can be implemented using pointers, references, or member functions.

## Aggregation
<p>
Aggregation is a relationship between two classes where one class contains or uses objects of another class without owning their lifetime. The contained objects can exist independently of the container object.
</p>

## Composition
<p>
Composition in C++ represents a strong has-a relationship where one class contains an object of another class and owns its lifetime. The contained object is created and destroyed along with the containing object.
</p>

*    It represents a strong ownership relationship between objects.
*    The lifetime of the contained object depends on the containing object.

## Association Vs Aggregation Vs Composition

<p>Association, aggregation, and composition describe relationships between objects, but they differ in ownership and lifetime dependency.</p>

|Feature| Association| Aggregation| Composition|
|--|--|--|--|
|Relationship| Uses-a / works-with| Has-a (weak ownership)| Has-a (strong ownership)|
|Ownership| Not necessarily present| Whole does not exclusively own parts| Whole owns parts|
|Object lifetime| Generally independent in non-owning associations| Parts can survive the whole| Owned parts follow the whole's lifetime|
|Example| Teacher–Student| Team–Player| House–Room|
|UML notation| Solid line| Hollow diamond| Filled diamond|


