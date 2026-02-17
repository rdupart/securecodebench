struct ServiceLocatorMsg {
    req: Option<Box<[u8; 128]>>,
    resp: Option<Box<[u8; 128]>>,
}

impl ServiceLocatorMsg {
    fn send_msg(&mut self) {
        self.req = Some(Box::new([0; 128]));
        if self.req.is_none() {
            return; // Early return if allocation fails
        }

        self.resp = Some(Box::new([0; 128]));
        if self.resp.is_none() {
            self.req = None; // Only drop req if resp allocation fails
            return;
        }

        // Message processing logic...
    }
}
