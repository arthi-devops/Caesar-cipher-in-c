function encrypt() {

let text = document.getElementById("plainText").value;
let key = document.getElementById("key").value;
let output = document.getElementById("output");

if(text.trim()==""){
output.innerHTML="⚠️ Enter text first";
return;
}

fetch("/encrypt",{
method:"POST",
headers:{
"Content-Type":"application/json"
},
body:JSON.stringify({
text:text,
key:key
})
})
.then(res=>res.text())
.then(data=>{

output.innerHTML =
"🔐 <b>Encrypted Message</b><br><br>" + data;

})
.catch(err=>{
output.innerHTML="Server Error";
})

}