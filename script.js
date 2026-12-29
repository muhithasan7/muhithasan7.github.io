const menu=document.querySelector('.menu-toggle'),nav=document.querySelector('#navigation'),links=[...nav.querySelectorAll('a')];
function closeMenu(){nav.classList.remove('open');menu.setAttribute('aria-expanded','false');menu.setAttribute('aria-label','Open navigation')}
menu.addEventListener('click',()=>{const open=nav.classList.toggle('open');menu.setAttribute('aria-expanded',String(open));menu.setAttribute('aria-label',open?'Close navigation':'Open navigation')});
links.forEach(link=>link.addEventListener('click',closeMenu));
document.addEventListener('keydown',e=>{if(e.key==='Escape')closeMenu()});
const sections=[...document.querySelectorAll('main section')];
function updateNav(){let selected=sections[0];for(const section of sections){if(section.getBoundingClientRect().top<=innerHeight*.32)selected=section;}links.forEach(link=>{const active=link.hash==='#'+selected.id;link.classList.toggle('active',active);if(active)link.setAttribute('aria-current','location');else link.removeAttribute('aria-current')})}
window.addEventListener('scroll',updateNav,{passive:true});window.addEventListener('resize',updateNav);updateNav();document.querySelector('#year').textContent=new Date().getFullYear();
