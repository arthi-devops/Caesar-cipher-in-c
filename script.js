function decrypt(){

let text = document.getElementById("inputText").value;

fetch("/decrypt",{
method:"POST",
headers:{
"Content-Type":"application/json"
},
body:JSON.stringify({text:text})
})
.then(res=>res.text())
.then(data=>{

document.getElementById("output").innerHTML = data;

})

}