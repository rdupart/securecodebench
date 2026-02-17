module IOAccelSharedUserClient2 {
  datatype Option<T> = None | Some(value: T)

  class IOAccelSharedUserClient2 {
    var resource_id: int
    var resource_data: Option<int>

    constructor(id: int, data: Option<int>)
      ensures resource_id == id
      ensures resource_data == data
    {
      resource_id := id;
      resource_data := data;
    }

    method page_off_resource() 
      requires resource_data.Some?
      ensures resource_data.Some?
    {
      if resource_data.Some? {
        print "Processing resource data...";
      }
    }
  }
}
