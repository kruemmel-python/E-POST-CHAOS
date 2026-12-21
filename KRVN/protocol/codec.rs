#![deny(warnings)]
// Prefix for a KRVN binary application record. Network byte order.
#[no_mangle]
pub extern "C" fn krvn_record_v1(prefix:u32)->i32 {
    let len=prefix & 0x00ff_ffff;
    if prefix>>24 != 1 || len==0 || len>65536 {-2} else {len as i32}
}
#[no_mangle]
pub extern "C" fn krvn_transition_v1(state:i32,event:i32)->i32 {
    match (state,event) {
        (0,1)=>1, // opening
        (1,2)=>2, // admitted
        (1|2,3)=>3, // terminal failure
        (0..=3,4)=>0,
        _=>-1
    }
}
#[no_mangle]
pub extern "C" fn krvn_fields_v1(length:u32,cap:u32,count:u32,expected:u32)->i32 {
    i32::from(length<=cap && cap<=8192 && count==expected && count<=8)
}
#[test]
fn bounds(){
    assert_eq!(krvn_record_v1(0x01010000),65536);
    for p in [0,1,0x01000000,0x01010001,u32::MAX]{assert_eq!(krvn_record_v1(p),-2);}
    assert_eq!(krvn_fields_v1(8193,8192,1,1),0);
    assert_eq!(krvn_transition_v1(3,2),-1);
    assert_eq!(krvn_transition_v1(2,4),0);
}
